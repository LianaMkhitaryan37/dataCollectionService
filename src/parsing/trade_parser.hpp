#pragma once

#include <optional>

#include "../utils/trade_event.hpp"

class Parser {
public:
    static std::optional<TradeEvent> parseTrade(const std::string& msg);
};