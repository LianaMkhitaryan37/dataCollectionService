#include "aggregator.hpp"

Aggregator::Aggregator(std::chrono::milliseconds window) : window_(window) {}

void Aggregator::addTrade(const std::string &symbol,
                          double price,
                          double qty,
                          bool maker,
                          uint64_t timestampMs)
{
    uint64_t windowBegin = timestampMs - (timestampMs % window_.count());
    auto &entry = data_[symbol];

    if (entry.windowStartMs == 0)
    {
        // very first trade for this symbol – just initialise windowStart
        entry.windowStartMs = windowBegin;
    }

    if (windowBegin != entry.windowStartMs)
    {
        // we moved into a new time bucket; reset previous stats
        entry.reset();
        entry.windowStartMs = windowBegin;
    }

    entry.update(price, qty, maker);
}

const std::unordered_map<std::string, Aggregator::SymbolState>& Aggregator::getState() const
{
    return data_;
}
