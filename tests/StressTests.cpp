#include "helpers/MarketSimulator.hpp"
#include <gtest/gtest.h>
#include <atomic>
#include <aggregator.hpp>
#include <parsing/trade_parser.hpp>
#include "helpers/StatsTestAccessor.hpp"

TEST(StressTests, HandlesSimulatedMarketLoad)
{
    Aggregator agg(std::chrono::milliseconds(1000));

    MarketSimulator sim({"BTCUSDT", "ETHUSDT", "BNBUSDT"});

    std::atomic<int> processed{0};

    sim.start(10000, [&](const std::string &msg)
              {
                  auto tradeOptional = Parser::parseTrade(msg);

                  EXPECT_TRUE(tradeOptional.has_value());
                  decltype(auto) trade = tradeOptional.value();
                  agg.addTrade(trade.symbol, trade.price, trade.quantity, trade.maker, trade.timestamp);

                  processed++; });

    std::this_thread::sleep_for(std::chrono::seconds(3));

    sim.stop();

    EXPECT_GT(processed.load(), 10000);
}

TEST(StressTests, AggregatorHandlesTimeDrift)
{
    Aggregator agg(std::chrono::milliseconds(1000));

    MarketSimulator sim({"BTCUSDT"});

    std::atomic<int> processed{0};

    sim.startTimeDriftSimulation(
        5000, // 5000 msgs/sec
        -200, // up to 200ms late
        200,  // up to 200ms early
        [&](const std::string &msg)
        {
            auto tradeOptional = Parser::parseTrade(msg);

            EXPECT_TRUE(tradeOptional.has_value());
            decltype(auto) trade = tradeOptional.value();
            agg.addTrade(trade.symbol, trade.price, trade.quantity, trade.maker, trade.timestamp);
            processed++;
        });

    std::this_thread::sleep_for(std::chrono::seconds(2));
    sim.stop();

    // Check aggregator statistics
    const auto& state = agg.getState();
    ASSERT_TRUE(state.contains("BTCUSDT"));

    const auto& stats = access(state.at("BTCUSDT"));
    EXPECT_GT(stats.tradeCount(), 0);
    EXPECT_GE(stats.minPrice(), 10000);
    EXPECT_LE(stats.maxPrice(), 60000); 
}