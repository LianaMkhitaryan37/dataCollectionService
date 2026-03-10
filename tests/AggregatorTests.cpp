/*TEST(AggregatorTests, CorrectStatistics)
{
    Aggregator agg(1000);

    agg.addTrade("BTCUSDT", 100, 1);
    agg.addTrade("BTCUSDT", 110, 2);

    auto stats = agg.getStats("BTCUSDT");

    EXPECT_EQ(stats.tradeCount, 2);
    EXPECT_DOUBLE_EQ(stats.minPrice, 100);
    EXPECT_DOUBLE_EQ(stats.maxPrice, 110);
    EXPECT_DOUBLE_EQ(stats.volume, 3);
}

TEST(AggregatorTests, WindowExpiration)
{
    Aggregator agg(100);

    agg.addTrade("BTCUSDT", 100, 1);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    agg.addTrade("BTCUSDT", 110, 1);

    auto stats = agg.getStats("BTCUSDT");

    EXPECT_EQ(stats.tradeCount, 1);
}

TEST(MarketAggregatorTests, TracksMinAndMaxPrice)
{
    MarketAggregator agg;

    agg.processTrade({"BTCUSDT", 200, 1, 1});
    agg.processTrade({"BTCUSDT", 100, 1, 2});
    agg.processTrade({"BTCUSDT", 300, 1, 3});

    EXPECT_DOUBLE_EQ(agg.minPrice(), 100);
    EXPECT_DOUBLE_EQ(agg.maxPrice(), 300);
}
    */