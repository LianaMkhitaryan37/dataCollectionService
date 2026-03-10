#pragma once

#include <string>
#include <vector>
#include <functional>
#include <atomic>
#include <thread>

class MarketSimulator
{
public:
    using Callback = std::function<void(const std::string&)>;

    MarketSimulator(const std::vector<const std::string&>& symbols);

    void start(int messagesPerSecond, Callback callback);
    void stop();
    void startTimeDriftSimulation(
        int messagesPerSecond,
        int driftMsMin,
        int driftMsMax,
        Callback callback);
private:
    std::vector<const std::string& > _symbols;

    std::atomic<bool> _running{false};
    std::thread _worker;

private:
    std::string generateMessage();
};