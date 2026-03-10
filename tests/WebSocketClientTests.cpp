/*TEST(WebSocketClientTests, ConnectsSuccessfullyToEndpoint)
{
    MockWebSocketTransport transport;

    EXPECT_CALL(transport, connect("wss://stream.binance.com:9443/ws"))
        .Times(1)
        .WillOnce(Return(true));

    WebSocketClient client(&transport);

    bool result = client.connect();

    EXPECT_TRUE(result);
}

TEST(WebSocketClientTests, ReturnsFalseWhenConnectionFails)
{
    MockWebSocketTransport transport;

    EXPECT_CALL(transport, connect(::testing::_))
        .WillOnce(Return(false));

    WebSocketClient client(&transport);

    EXPECT_FALSE(client.connect());
}

TEST(WebSocketClientTests, TriggersReconnectWhenConnectionDrops)
{
    MockReconnectManager reconnect;

    WebSocketClient client(nullptr, &reconnect);

    EXPECT_CALL(reconnect, scheduleReconnect())
        .Times(1);

    client.onConnectionClosed();
}
    */