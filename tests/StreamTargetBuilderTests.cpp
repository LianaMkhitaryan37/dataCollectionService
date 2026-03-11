#include <gtest/gtest.h>

#include <utils/stream_target_builder.hpp>

TEST(StreamTargetBuilderTests, BuildSingleStream)
{
    std::vector<std::string> streams = {"btc"};
    std::string expected = "/stream?streams=btc";
    EXPECT_EQ(StreamTargetBuilder::build(streams), expected);
}

TEST(StreamTargetBuilderTests, BuildMultipleStreams)
{
    std::vector<std::string> streams = {"btc", "eth", "usdt"};
    std::string expected = "/stream?streams=btc/eth/usdt";
    EXPECT_EQ(StreamTargetBuilder::build(streams), expected);
}

TEST(StreamTargetBuilderTests, BuildTwoStreams)
{
    std::vector<std::string> streams = {"btcusdt", "ethusdt"};
    std::string expected = "/stream?streams=btcusdt/ethusdt";
    EXPECT_EQ(StreamTargetBuilder::build(streams), expected);
}