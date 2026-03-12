#include <gtest/gtest.h>

#include <aggregator.hpp>
#include <thread>

#include "helpers/StatsTestAccessor.hpp"

TEST(AggregatorTests, CorrectStatistics)
{
    Aggregator agg(std::chrono::milliseconds(1000));

    // two trades within the same 1‑second window (timestamps in ms)
    agg.addTrade("BTCUSDT", 100, 1, false, 1000);
    agg.addTrade("BTCUSDT", 110, 2, true, 1500);

    const auto& state = agg.getState();
    ASSERT_TRUE(state.contains("BTCUSDT"));

    const auto& stats = access(state.at("BTCUSDT"));

    EXPECT_EQ(stats.tradeCount(), 2);
    EXPECT_DOUBLE_EQ(stats.minPrice(), 100);
    EXPECT_DOUBLE_EQ(stats.maxPrice(), 110);
    EXPECT_DOUBLE_EQ(stats.volumeSum(), 320);
}


TEST(AggregatorTests, WindowExpiration)
{
    Aggregator agg(std::chrono::milliseconds(100));

    // first trade at t=100 belongs to window [100,200)
    agg.addTrade("BTCUSDT", 100, 1, false, 100);
    // second trade at t=150 should fall in same window
    agg.addTrade("BTCUSDT", 110, 1, false, 150);
    // third trade at t=250 is in the next window -> previous stats reset
    agg.addTrade("BTCUSDT", 120, 1, false, 250);

    const auto& state = agg.getState();
    ASSERT_TRUE(state.contains("BTCUSDT"));

    const auto& stats = access(state.at("BTCUSDT"));

    EXPECT_EQ(stats.tradeCount(), 1);
    EXPECT_DOUBLE_EQ(stats.minPrice(), 120);
    EXPECT_DOUBLE_EQ(stats.maxPrice(), 120);
}
