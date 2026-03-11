#pragma once 

struct TradeEvent {
    bool maker;
    char symbol[16]; 
    double price;
    double quantity;
    uint64_t timestamp;
    uint64_t trade_id; // sequence tracking
};
