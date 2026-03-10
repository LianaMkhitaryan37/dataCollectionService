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
// class Aggregator {
// public:
//     struct SymbolState : Stats {
//         double price_volume_sum = 0.0;
//     };

//     explicit Aggregator(size_t symbol_count)
//         : states_(symbol_count)
//     {}

//     void addTrade(uint32_t id, double price, double qty) noexcept
//     {
//         auto& s = states_[id];

//         s.volume += qty;
//         s.price_volume_sum += price * qty;

//         if (s.trades == 0) {
//             s.high = s.low = price;
//         } else {
//             s.high = std::max(s.high, price);
//             s.low  = std::min(s.low, price);
//         }

//         s.trades++;

//         // compute VWAP lazily only when needed
//         s.vwap = s.price_volume_sum / s.volume;
//     }

//     template<typename Fn>
//     void forEach(Fn&& fn) const
//     {
//         for (size_t i = 0; i < states_.size(); ++i) {
//             fn(i, static_cast<const Stats&>(states_[i]));
//         }
//     }

//     void reset() noexcept
//     {
//         for (auto& s : states_) {
//             s = SymbolState{};
//         }
//     }

//     size_t size() const noexcept
//     {
//         return states_.size();
//     }

// private:
//     std::vector<SymbolState> states_;
// };
// const std::unordered_map<std::string, Stats>& Aggregator::getStats() const
// {
//     return data_;
// }
