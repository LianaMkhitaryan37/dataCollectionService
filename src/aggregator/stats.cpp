#include <limits>
#include <ostream>

#include "stats.hpp"

void Stats::update(double price, double qty, bool maker)
{
    trades++;
    volume += price * qty;
    if (price < min_price)
        min_price = price;
    if (price > max_price)
        max_price = price;
    (maker) ? sell++ : buy++;
}

void Stats::reset()
{
    trades = buy = sell = 0;
    volume = 0;
    min_price = std::numeric_limits<double>::max();
    max_price = 0;
}

bool Stats::isEmpty() const {
    return trades == 0;
}

std::ostream &operator<<(std::ostream &os, const Stats &v)
{
    return os << " trades=" << v.trades
              << " volume=" << v.volume
              << " min=" << v.min_price
              << " max=" << v.max_price
              << " buy=" << v.buy
              << " sell=" << v.sell
              << "\n";
}