#pragma once

#include <optional>

#include "../types/trade_event.hpp"

class Parser {
public:
    static std::optional<TradeEvent> parseTrade(const std::string& msg);
};