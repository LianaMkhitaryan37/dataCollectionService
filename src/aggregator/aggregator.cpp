#include "aggregator.hpp"

Aggregator::Aggregator(std::chrono::milliseconds window) : window_(window) {}

void Aggregator::addTrade(const std::string &symbol, double price, double qty, bool maker)
{
    auto now = clock::now();
    auto &entry = data_[symbol];

    if (entry.windowStart.time_since_epoch().count() == 0)
        entry.windowStart = now;

    if (now - entry.windowStart >= window_)
    {
        entry.reset();
        entry.windowStart = now;
    }

    entry.update(price, qty, maker);
}

const std::unordered_map<std::string, Aggregator::SymbolState>&  Aggregator::getState() const{
    return data_;
}
