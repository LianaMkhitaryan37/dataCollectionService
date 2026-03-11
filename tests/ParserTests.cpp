
#include <gtest/gtest.h>

#include <parsing/trade_parser.hpp>

TEST(ParserTests, ValidTradeMessage)
{
    std::string msg = R"({
    "data": {
        "e": "trade",           
        "E": 1672515782136,     
        "s": "BNBBTC",          
        "t": 12345,             
        "p": "0.001",          
        "q": "100",             
        "T": 1672515782136,    
        "m": true  
    }            
    })";

    auto tradeOptional = Parser::parseTrade(msg);

    EXPECT_TRUE(tradeOptional.has_value());
    decltype(auto) trade = tradeOptional.value();
    EXPECT_EQ(std::string(trade.symbol), "BNBBTC");
    EXPECT_DOUBLE_EQ(trade.price, 0.001);
    EXPECT_DOUBLE_EQ(trade.quantity, 100.0);
}

TEST(ParserTests, RejectsMalformedJson)
{
    Parser parser;

    std::string json = "{invalid json}";

    EXPECT_FALSE(parser.parseTrade(json).has_value());
}

TEST(ParserTests, HandlesMissingFieldsGracefully)
{
    Parser parser;

    std::string json =
        R"("data": {{"e":"trade","s":"BTCUSDT"}})";

    EXPECT_FALSE(
        parser.parseTrade(json).has_value());
}
