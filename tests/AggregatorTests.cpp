#include <gtest/gtest.h>

#include <aggregator.hpp>
#include <thread>

#include "helpers/StatsTestAccessor.hpp"

TEST(AggregatorTests, CorrectStatistics)
{
    Aggregator agg(std::chrono::milliseconds(1000));

    agg.addTrade("BTCUSDT", 100, 1, false);
    agg.addTrade("BTCUSDT", 110, 2, true);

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

    agg.addTrade("BTCUSDT", 100, 1, false);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    agg.addTrade("BTCUSDT", 110, 1, false);

    const auto& state = agg.getState();
    ASSERT_TRUE(state.contains("BTCUSDT"));

    const auto& stats = access(state.at("BTCUSDT"));

    EXPECT_EQ(stats.tradeCount(), 1);
    EXPECT_DOUBLE_EQ(stats.minPrice(), 110);
    EXPECT_DOUBLE_EQ(stats.maxPrice(), 110);
}
