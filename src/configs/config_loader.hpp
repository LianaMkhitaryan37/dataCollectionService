#pragma once

#include <string>
#include <vector>

#pragma once

#include <string>
#include <vector>

class ConfigLoader
{
public:
    static ConfigLoader& instance();

    void load(const std::string& path);

    const std::vector<std::string>& tradingPairs() const noexcept;
    int aggregationWindowMs() const noexcept;
    int serializationIntervalMs() const noexcept;

private:
    ConfigLoader() = default;
    ~ConfigLoader() = default;
    ConfigLoader(const ConfigLoader&) = delete;
    ConfigLoader& operator=(const ConfigLoader&) = delete;

    std::vector<std::string> _trading_pairs;
    int _aggregation_window_ms = 0;
    int _serialization_interval_ms = 0;
};