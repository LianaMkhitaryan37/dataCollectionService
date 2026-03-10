#include <iostream> 
#include <thread>
#include <chrono>  

#include "../types/shut_down.hpp"
#include "runner.hpp"
#include "../monitoring/metrics.hpp"
#include "../aggregator/aggregator.hpp"
#include "../aggregator/stats_writer.hpp"
#include "../queue/queue_manager.hpp"
#include "../network/websocket_client.hpp"
#include "../parsing/trade_parser.hpp"

void monitoring_thread()
{
    while(!Shutdown::requested())
    {
        std::cout
            << "raw_drops=" << Metrics::rawQueueDrops
            << " trade_drops=" << Metrics::tradeQueueDrops
            << " parse_errors=" << Metrics::parseErrors
            << std::endl;

        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
}

void aggregator_thread()
{
    Aggregator aggregator(std::chrono::milliseconds(5000));
    StatsFileWriter writer("aggregated_stats.log");

    std::unordered_map<std::string, uint64_t> lastTradeId;

    constexpr auto flushInterval = std::chrono::seconds(5);
    auto nextFlush = std::chrono::steady_clock::now() + flushInterval;
    auto& trade_queue = QueueManager::instance().tradeQueue();

    while (!Shutdown::requested())
    {
        TradeEvent ev;

        if (trade_queue.pop(ev))
        {
            const std::string symbol(ev.symbol);

            auto [it, inserted] =
                lastTradeId.try_emplace(symbol, ev.trade_id);

            if (!inserted && ev.trade_id <= it->second)
                continue;

            it->second = ev.trade_id;

            aggregator.addTrade(symbol, ev.price, ev.quantity, ev.maker);
        }

        const auto now = std::chrono::steady_clock::now();

        if (now >= nextFlush)
        {
            writer.write(aggregator.getState());

            nextFlush += flushInterval;
        }

        if (!trade_queue.read_available())
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void parser_thread() {
    std::unordered_map<std::string, uint64_t> last_trade_id;

    auto& raw_queue   = QueueManager::instance().rawQueue();
    auto& trade_queue = QueueManager::instance().tradeQueue();

    while (!Shutdown::requested()) {
        std::string msg;

        if (raw_queue.pop(msg)) {

            auto tradeOpt = Parser::parseTrade(msg);
            if (!tradeOpt.has_value())
                continue;

            TradeEvent ev = *tradeOpt;
            std::string symbol(ev.symbol);

            // Sequence gap detection
            auto it = last_trade_id.find(symbol);
            if (it != last_trade_id.end()) {
                if (ev.trade_id != it->second + 1) {
                    std::cerr << "[Gap] " << symbol
                              << " last=" << it->second
                              << " current=" << ev.trade_id << "\n";

                    // fetch_missing_trades(symbol, it->second + 1, ev.trade_id - 1);
                }
            }

            last_trade_id[symbol] = ev.trade_id;

            // Push to lock-free trade queue
            while (!trade_queue.push(ev)) {
                std::this_thread::yield(); // spin if full
            }

        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
}

void Runner::run() {
    BinanceWebSocketClient client;

    std::thread net_thread(
        [&](){ client.run(); });

    std::thread parser(parser_thread);
    std::thread agg(aggregator_thread);
    std::thread monitoring(monitoring_thread);
    net_thread.join();
    parser.join();
    agg.join();
    monitoring.join();
}