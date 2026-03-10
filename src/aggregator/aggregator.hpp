#pragma once

#include "stats.hpp"

#include <chrono>


class Aggregator
{
private: 
    using clock = std::chrono::steady_clock;

    struct SymbolState : public Stats
    {
        clock::time_point windowStart{};
    };
public:
    explicit Aggregator(std::chrono::milliseconds window);

    void addTrade(const std::string &symbol, double price, double qty, bool maker);
   
    const std::unordered_map<std::string, SymbolState>& getState() const; 
private:
    std::unordered_map<std::string, SymbolState> data_;
    std::chrono::milliseconds window_;
};