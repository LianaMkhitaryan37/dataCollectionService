
#include <aggregator/stats.hpp>

class StatsTestAccessor : public Stats
{
public:
    uint64_t tradeCount() const { return trades; }
    uint64_t buyCount() const { return buy; }
    uint64_t sellCount() const { return sell; }
    double volumeSum() const { return volume; }
    double minPrice() const { return min_price; }
    double maxPrice() const { return max_price; }
};

static const StatsTestAccessor& access(const Stats& s)
{
    return reinterpret_cast<const StatsTestAccessor&>(s);
}
