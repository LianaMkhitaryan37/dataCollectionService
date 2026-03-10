/*#include "MarketSimulator.h"
#include "Aggregator.h"
#include "Parser.h"

#include <gtest/gtest.h>
#include <atomic>

TEST(StressTests, HandlesSimulatedMarketLoad)
{
    Aggregator agg(1000);

    MarketSimulator sim({"BTCUSDT","ETHUSDT","BNBUSDT"});

    std::atomic<int> processed{0};

    sim.start(10000, [&](const std::string& msg){

        auto trade = Parser::parseTrade(msg);

        agg.addTrade(trade.symbol, trade.price, trade.quantity);

        processed++;

    });

    std::this_thread::sleep_for(std::chrono::seconds(3));

    sim.stop();

    EXPECT_GT(processed.load(), 10000);
}

TEST(StressTests, AggregatorHandlesTimeDrift)
{
    Aggregator agg(1000); // 1-second aggregation window

    MarketSimulator sim({"BTCUSDT"});

    std::atomic<int> processed{0};

    sim.startTimeDriftSimulation(
        5000,    // 5000 msgs/sec
        -200,    // up to 200ms late
        200,     // up to 200ms early
        [&](const std::string& msg){
            auto trade = Parser::parseTrade(msg);
            agg.addTrade(trade.symbol, trade.price, trade.quantity);
            processed++;
        }
    );

    std::this_thread::sleep_for(std::chrono::seconds(2));
    sim.stop();

    // Check aggregator statistics
    auto stats = agg.getStats("BTCUSDT");

    EXPECT_GT(stats.tradeCount, 0);
    EXPECT_GE(stats.minPrice, 10000); // assuming your simulator min price
    EXPECT_LE(stats.maxPrice, 60000); // assuming your simulator max price
}
    */