#include <iostream>
#include <thread>
#include <chrono>
#include <unordered_map>

#include "../utils/shut_down.hpp"
#include "runner.hpp"
#include "../monitoring/metrics.hpp"
#include "../aggregator/aggregator.hpp"
#include "../aggregator/stats_writer.hpp"
#include "../queue/queue_manager.hpp"
#include "../network/websocket_client.hpp"
#include "../parsing/trade_parser.hpp"
#include "../configs/config_loader.hpp"

namespace
{

    using Clock = std::chrono::steady_clock;

    constexpr auto kIdleSleep = std::chrono::milliseconds(1);
    constexpr auto kMonitoringTick = std::chrono::seconds(10);

    void monitoringThread()
    {
        while (!Shutdown::requested())
        {
            if (Metrics::rawQueueDrops > 0 || Metrics::tradeQueueDrops > 0 || Metrics::parseErrors > 0)
            {

                std::cout
                    << "raw_drops=" << Metrics::rawQueueDrops
                    << " trade_drops=" << Metrics::tradeQueueDrops
                    << " parse_errors=" << Metrics::parseErrors
                    << std::endl;
            }
            std::this_thread::sleep_for(kMonitoringTick);
        }
    }

    void parserThread()
    {
        auto &rawQueue = QueueManager::instance().rawQueue();
        auto &tradeQueue = QueueManager::instance().tradeQueue();

        std::unordered_map<std::string, uint64_t> lastTradeId;
        lastTradeId.reserve(256);

        while (!Shutdown::requested())
        {
            std::string msg;

            if (!rawQueue.pop(msg))
            {
                std::this_thread::sleep_for(kIdleSleep);
                continue;
            }
            auto tradeOpt = Parser::parseTrade(msg);
            if (!tradeOpt)
            {
                Metrics::tradeQueueDrops++;
                continue;
            }

            TradeEvent &ev = *tradeOpt;

            auto &lastId = lastTradeId[ev.symbol];

            if (lastId && ev.trade_id <= lastId)
                continue;

            if (lastId && ev.trade_id != lastId + 1)
            {
                std::cerr
                    << "[Gap] " << ev.symbol
                    << " last=" << lastId
                    << " current=" << ev.trade_id
                    << std::endl;

                Metrics::tradeQueueDrops++;
            }

            lastId = ev.trade_id;

            while (!tradeQueue.push(ev))
            {
                std::this_thread::yield();
            }
        }
    }

    void aggregatorThread()
    {
        const auto &configs = ConfigLoader::instance();
        const auto &aggregationWind = std::chrono::milliseconds(configs.aggregationWindowMs());
        Aggregator aggregator(aggregationWind);
        StatsFileWriter writer("aggregated_stats.log");

        auto &tradeQueue = QueueManager::instance().tradeQueue();
        const auto &flushInterval = std::chrono::milliseconds(configs.serializationIntervalMs());
        auto nextFlush = Clock::now() + flushInterval;

        while (!Shutdown::requested())
        {
            TradeEvent ev;

            if (tradeQueue.pop(ev))
            {
                // use the exchange-provided timestamp for windowing
                aggregator.addTrade(ev.symbol, ev.price, ev.quantity, ev.maker, ev.timestamp);
                continue;
            }

            const auto now = Clock::now();

            if (now >= nextFlush)
            {
                writer.write(aggregator.getState());
                nextFlush += flushInterval;
            }

            std::this_thread::sleep_for(kIdleSleep);
        }
    }

} // namespace

void Runner::run()
{
    ConfigLoader::instance().load("config.json");

    BinanceWebSocketClient client;

    std::thread networkThread([&client]
                              { client.run(); });

    std::thread parser(parserThread);
    std::thread aggregator(aggregatorThread);
    std::thread monitoring(monitoringThread);

    networkThread.join();
    parser.join();
    aggregator.join();
    monitoring.join();
}