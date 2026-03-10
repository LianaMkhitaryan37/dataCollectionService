#include "trade_parser.hpp"

#include <rapidjson/document.h>
#include <string>
#include <algorithm>

std::optional<TradeEvent> Parser::parseTrade(const std::string &msg)
{
    rapidjson::Document doc;
    rapidjson::ParseResult ok = doc.Parse(msg.c_str());
    if (!ok)
        return std::nullopt;

    if (!doc.HasMember("data") || !doc["data"].IsObject())
        return std::nullopt;

    const auto &data = doc["data"];

    if (!data.HasMember("s") || !data.HasMember("p") ||
        !data.HasMember("q") || !data.HasMember("T") ||
        !data.HasMember("m") || !data.HasMember("t"))
        return std::nullopt;

    TradeEvent ev{};

    std::string symbol = data["s"].GetString();
    size_t len = std::min(symbol.size(), sizeof(ev.symbol) - 1);

    memcpy(ev.symbol, symbol.data(), len);
    ev.symbol[len] = '\0';

    ev.price = std::stod(data["p"].GetString());
    ev.quantity = std::stod(data["q"].GetString());
    ev.timestamp = data["T"].GetUint64();
    ev.maker = data["m"].GetBool();
    ev.trade_id = data["t"].GetUint64();

    return ev;
}