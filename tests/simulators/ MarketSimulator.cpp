#include "MarketSimulator.h"
#include <random>
#include <chrono>
#include <sstream>

MarketSimulator::MarketSimulator(const std::vector<const std::string& >& symbols)
    : _symbols(std::move(symbols))
{}

void MarketSimulator::start(int messagesPerSecond, Callback callback)
{
    _running = true;

    _worker = std::thread([=]() {

        using namespace std::chrono;

        auto interval = microseconds(1000000 / messagesPerSecond);

        while(_running)
        {
            callback(generateMessage());

            std::this_thread::sleep_for(interval);
        }

    });
}

void MarketSimulator::stop()
{
    _running = false;

    if(_worker.joinable())
        _worker.join();
}

std::string MarketSimulator::generateMessage()
{
    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<> symbolDist(0, _symbols.size()-1);
    std::uniform_real_distribution<> priceDist(10000, 60000);
    std::uniform_real_distribution<> qtyDist(0.01, 2);

    std::string symbol = _symbols[symbolDist(rng)];
    double price = priceDist(rng);
    double qty = qtyDist(rng);

    long timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    std::stringstream ss;

    ss << "{"
       << "\"s\":\"" << symbol << "\","
       << "\"p\":\"" << price << "\","
       << "\"q\":\"" << qty << "\","
       << "\"T\":" << timestamp
       << "}";

    return ss.str();
}

void MarketSimulator::startTimeDriftSimulation(
    int messagesPerSecond,
    int driftMsMin,
    int driftMsMax,
    Callback callback)
{
    _running = true;
    _worker = std::thread([=]{
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<> driftDist(driftMsMin, driftMsMax);

        using namespace std::chrono;
        auto interval = microseconds(1000000 / messagesPerSecond);

        while(_running)
        {
            auto msg = generateMessage();
            int drift = driftDist(rng);
            size_t pos = msg.find("\"T\":");
            if(pos != std::string::npos)
            {
                size_t end = msg.find("}", pos);
                long ts = std::stol(msg.substr(pos+4, end-pos-4));
                ts += drift;
                msg.replace(pos+4, end-pos-4, std::to_string(ts));
            }

            callback(msg);
            std::this_thread::sleep_for(interval);
        }
    });
}