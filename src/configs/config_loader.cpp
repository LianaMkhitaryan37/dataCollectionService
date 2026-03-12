#include "config_loader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include <rapidjson/document.h>

ConfigLoader& ConfigLoader::instance()
{
    static ConfigLoader inst;
    return inst;
}

void ConfigLoader::load(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Failed to open config file: " + path);

    std::stringstream buffer;
    buffer << file.rdbuf();

    rapidjson::Document doc;
    if (doc.Parse(buffer.str().c_str()).HasParseError())
        throw std::runtime_error("Invalid JSON in config file");

    if (!doc.HasMember("trading_pairs") || !doc["trading_pairs"].IsArray() || doc["trading_pairs"].Empty())
        throw std::runtime_error("Missing or invalid 'trading_pairs'");

    if (!doc.HasMember("aggregation_window_ms"))
        throw std::runtime_error("Missing 'aggregation_window_ms'");

    if (!doc.HasMember("serialization_interval_ms"))
        throw std::runtime_error("Missing 'serialization_interval_ms'");

    _trading_pairs.clear();
    for (const auto& p : doc["trading_pairs"].GetArray())
    {
        if (!p.IsString())
            throw std::runtime_error("Invalid trading pair entry");
        _trading_pairs.emplace_back(p.GetString());
    }

    _aggregation_window_ms = doc["aggregation_window_ms"].GetInt();
    _serialization_interval_ms = doc["serialization_interval_ms"].GetInt();
}

const std::vector<std::string>& ConfigLoader::tradingPairs() const noexcept
{
    return _trading_pairs;
}

int ConfigLoader::aggregationWindowMs() const noexcept
{
    return _aggregation_window_ms;
}

int ConfigLoader::serializationIntervalMs() const noexcept
{
    return _serialization_interval_ms;
}
