/*
TEST(StreamSubscriberTests, GeneratesCorrectSubscriptionMessage)
{
    BinanceStreamSubscriber sub;

    std::string msg = sub.createSubscribeMessage({"btcusdt@trade"});

    EXPECT_NE(msg.find("SUBSCRIBE"), std::string::npos);
    EXPECT_NE(msg.find("btcusdt@trade"), std::string::npos);
}

TEST(StreamSubscriberTests, SupportsMultipleStreams)
{
    BinanceStreamSubscriber sub;

    auto msg = sub.createSubscribeMessage({
        "btcusdt@trade",
        "ethusdt@trade",
        "bnbusdt@trade"
    });

    EXPECT_NE(msg.find("ethusdt@trade"), std::string::npos);
}
    */