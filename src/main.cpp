#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/lockfree/spsc_queue.hpp>
#include <rapidjson/document.h>
#include <rapidjson/error/en.h>

#include <thread>
#include <string>
#include <iostream>
#include <unordered_map>
#include <chrono>
#include <atomic>
#include <mutex>

#include "network/websocket_client.hpp"
#include "types/trade_event.hpp"
// #include "types/stats.hpp"
#include "queue/queue_manager.hpp"
#include "core/runner.hpp"
#include "types/shut_down.hpp"

using namespace std::chrono_literals;

/*
// -------------------- Mock REST recovery --------------------
void fetch_missing_trades(const std::string& symbol, uint64_t from_id, uint64_t to_id) {
    std::cerr << "[Recovery] Missing trades for " << symbol 
              << " from " << from_id << " to " << to_id << "\n";
    // In production: HTTP GET https://api.binance.com/api/v3/aggTrades?symbol=SYMBOL&fromId=FROM&toId=TO
}

//-------------------- Parser Thread --------------------
void parser_thread() {
    std::unordered_map<std::string, uint64_t> last_trade_id;
    auto& raw_queue = QueueManager::instance().rawQueue();
    auto& trade_queue = QueueManager::instance().tradeQueue();
    while (true) {
        std::string msg;
        
        if (raw_queue.pop(msg)) {
            try {
                rapidjson::Document doc;
                rapidjson::ParseResult ok = doc.Parse(msg.c_str());
                if (!ok) {
                    std::cerr << "JSON parse error: " 
                              << rapidjson::GetParseError_En(ok.Code())
                              << " at offset " << ok.Offset() << "\n";
                    continue;
                }

                if (!doc.HasMember("data") || !doc["data"].IsObject()) continue;
                const auto& data = doc["data"];

                if (!data.HasMember("s") || !data.HasMember("p") || 
                    !data.HasMember("q") || !data.HasMember("T") ||
                    !data.HasMember("m") || !data.HasMember("t")) {
                    continue; // skip invalid
                }

                std::string symbol = data["s"].GetString();
                double price = std::stod(data["p"].GetString());
                double qty   = std::stod(data["q"].GetString());
                uint64_t timestamp = data["T"].GetUint64();
                bool maker = data["m"].GetBool();
                uint64_t trade_id = data["t"].GetUint64();

                // Sequence gap detection
                if (last_trade_id.count(symbol) > 0) {
                    if (trade_id != last_trade_id[symbol] + 1) {
                        std::cerr << "[Gap] " << symbol 
                                  << " last=" << last_trade_id[symbol]
                                  << " current=" << trade_id << "\n";

                        fetch_missing_trades(symbol, last_trade_id[symbol] + 1, trade_id - 1);
                    }
                }
                last_trade_id[symbol] = trade_id;

                // Fill TradeEvent
                TradeEvent ev{};
                size_t len = symbol.size() < sizeof(ev.symbol)-1 ? symbol.size() : sizeof(ev.symbol)-1;
                memcpy(ev.symbol, symbol.data(), len);
                ev.symbol[len] = '\0';
                ev.price = price;
                ev.quantity = qty;
                ev.timestamp = timestamp;
                ev.maker = maker;
                ev.trade_id = trade_id;

                // Push to lock-free trade queue
                while(!trade_queue.push(ev)) {
                    std::this_thread::yield(); // spin if full
                }

            } catch(const std::exception& e) {
                std::cerr << "Parser exception: " << e.what() << "\n";
                continue;
            } catch(...) {
                continue; // skip unknown errors
            }
        } else {
            std::this_thread::sleep_for(1ms);
        }
    }
}
// -------------------- Aggregator Thread --------------------
void aggregator_thread() {
    std::unordered_map<std::string, Stats> stats;
    std::unordered_map<std::string, uint64_t> agg_last_trade_id;

    uint64_t window_ms = 5000;
    uint64_t window_start = 0;
    auto& trade_queue = QueueManager::instance().tradeQueue();

    while(!Shutdown::requested()) {
        TradeEvent ev;
        if(trade_queue.pop(ev)) {
            std::string sym(ev.symbol);

            // Skip duplicate / out-of-order trades
            if(agg_last_trade_id.count(sym) > 0) {
                if(ev.trade_id <= agg_last_trade_id[sym]) continue;
            }
            agg_last_trade_id[sym] = ev.trade_id;

            auto& s = stats[sym];
            s.update(ev.price, ev.quantity, ev.maker);

            if(window_start == 0) window_start = ev.timestamp;

            if(ev.timestamp >= window_start + window_ms) {
                std::cout << "timestamp=" << window_start << " ms\n";
                for(auto& [k, v]: stats) {
                    std::cout << "symbol=" << k
                              << " trades=" << v.trades
                              << " volume=" << v.volume
                              << " min=" << v.min_price
                              << " max=" << v.max_price
                              << " buy=" << v.buy
                              << " sell=" << v.sell
                              << "\n";
                    v.reset();
                }
                window_start = ev.timestamp;
                std::cout << std::endl;
            }

        } else {
            std::this_thread::sleep_for(1ms);
        }
    }
}
*/
// -------------------- Main --------------------
int main() {
   Runner::run();
}