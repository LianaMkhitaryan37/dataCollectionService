#pragma once

#include <limits>
#include <ostream>

class Stats
{
public:
    void update(double price, double qty, bool maker);
    void reset();
    bool isEmpty() const;
    friend std::ostream &operator<<(std::ostream &os, const Stats &v);
protected:
    uint64_t trades = 0;
    uint64_t buy = 0;
    uint64_t sell = 0;
    double volume = 0;
    double min_price{std::numeric_limits<double>::max()};
    double max_price = 0;
};
