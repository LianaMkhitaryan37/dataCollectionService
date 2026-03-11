#include <gtest/gtest.h>

#include <configs/config_loader.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>

class ConfigLoaderTests : public ::testing::Test
{
protected:
    std::string createTestConfigFile(const std::string& content, const std::string& filename = "test_config.json")
    {
        std::ofstream file(filename);
        file << content;
        file.close();
        return filename;
    }

    void cleanupTestFile(const std::string& filename)
    {
        std::filesystem::remove(filename);
    }
};

TEST_F(ConfigLoaderTests, LoadValidConfigFile)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT", "ETHUSDT"],
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_NO_THROW(ConfigLoader::instance().load(filename));

    const auto& pairs = ConfigLoader::instance().tradingPairs();
    EXPECT_EQ(pairs.size(), 2);
    EXPECT_EQ(pairs[0], "BTCUSDT");
    EXPECT_EQ(pairs[1], "ETHUSDT");
    EXPECT_EQ(ConfigLoader::instance().aggregationWindowMs(), 1000);
    EXPECT_EQ(ConfigLoader::instance().serializationIntervalMs(), 5000);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, LoadConfigWithSingleTradingPair)
{
    std::string config = R"({
        "trading_pairs": ["BNBBTC"],
        "aggregation_window_ms": 500,
        "serialization_interval_ms": 2000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_NO_THROW(ConfigLoader::instance().load(filename));

    const auto& pairs = ConfigLoader::instance().tradingPairs();
    EXPECT_EQ(pairs.size(), 1);
    EXPECT_EQ(pairs[0], "BNBBTC");

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnMissingTradingPairs)
{
    std::string config = R"({
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnInvalidTradingPairsNotArray)
{
    std::string config = R"({
        "trading_pairs": "BTCUSDT",
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnMissingAggregationWindow)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT"],
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnMissingSerializationInterval)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT"],
        "aggregation_window_ms": 1000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnInvalidTradingPairEntry)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT", 123],
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ThrowsOnNonExistentFile)
{
    EXPECT_THROW(ConfigLoader::instance().load("non_existent_file.json"), std::runtime_error);
}

TEST_F(ConfigLoaderTests, ThrowsOnMalformedJson)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT",
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_THROW(ConfigLoader::instance().load(filename), std::runtime_error);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, SingletonReturnsSameInstance)
{
    ConfigLoader& instance1 = ConfigLoader::instance();
    ConfigLoader& instance2 = ConfigLoader::instance();

    EXPECT_EQ(&instance1, &instance2);
}

TEST_F(ConfigLoaderTests, GettersReturnCorrectValues)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT", "ETHUSDT", "BNBBTC"],
        "aggregation_window_ms": 2500,
        "serialization_interval_ms": 10000
    })";

    std::string filename = createTestConfigFile(config);

    ConfigLoader::instance().load(filename);

    EXPECT_EQ(ConfigLoader::instance().aggregationWindowMs(), 2500);
    EXPECT_EQ(ConfigLoader::instance().serializationIntervalMs(), 10000);
    EXPECT_EQ(ConfigLoader::instance().tradingPairs().size(), 3);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, ClearsPreviousValuesOnNewLoad)
{
    std::string config1 = R"({
        "trading_pairs": ["BTCUSDT", "ETHUSDT"],
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename1 = createTestConfigFile(config1, "config1.json");
    ConfigLoader::instance().load(filename1);

    EXPECT_EQ(ConfigLoader::instance().tradingPairs().size(), 2);

    std::string config2 = R"({
        "trading_pairs": ["BNBBTC"],
        "aggregation_window_ms": 500,
        "serialization_interval_ms": 2000
    })";

    std::string filename2 = createTestConfigFile(config2, "config2.json");
    ConfigLoader::instance().load(filename2);

    EXPECT_EQ(ConfigLoader::instance().tradingPairs().size(), 1);
    EXPECT_EQ(ConfigLoader::instance().tradingPairs()[0], "BNBBTC");

    cleanupTestFile(filename1);
    cleanupTestFile(filename2);
}

TEST_F(ConfigLoaderTests, HandlesLargeConfigFile)
{
    std::stringstream config;
    config << R"({
        "trading_pairs": [)";

    for (int i = 0; i < 100; ++i)
    {
        if (i > 0) config << ",";
        config << "\"PAIR" << i << "\"";
    }

    config << R"(],
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000
    })";

    std::string filename = createTestConfigFile(config.str());

    EXPECT_NO_THROW(ConfigLoader::instance().load(filename));
    EXPECT_EQ(ConfigLoader::instance().tradingPairs().size(), 100);

    cleanupTestFile(filename);
}

TEST_F(ConfigLoaderTests, HandlesExtraJsonFields)
{
    std::string config = R"({
        "trading_pairs": ["BTCUSDT"],
        "aggregation_window_ms": 1000,
        "serialization_interval_ms": 5000,
        "extra_field": "should_be_ignored",
        "another_field": 12345
    })";

    std::string filename = createTestConfigFile(config);

    EXPECT_NO_THROW(ConfigLoader::instance().load(filename));
    EXPECT_EQ(ConfigLoader::instance().tradingPairs()[0], "BTCUSDT");

    cleanupTestFile(filename);
}
