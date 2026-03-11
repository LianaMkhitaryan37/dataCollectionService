#include <network/websocket_session.hpp>
#include <network/websocket_client.hpp>
#include <utils/shut_down.hpp>
#include <queue/message_sink.hpp>
#include <utils/clock.hpp>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>
#include <thread>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::Throw;

class MockWebSocket : public IWebSocketSession
{
public:
    MOCK_METHOD(void, connect,
                (const std::string &, const std::string &, const std::string &),
                (override));

    MOCK_METHOD(void, read, (std::string &), (override));

    MOCK_METHOD(void, close, (), (override));
};

class MockSink : public IMessageSink
{
public:
    MOCK_METHOD(void, push, (std::string), (override));
};

class MockClock : public IClock
{
public:
    MOCK_METHOD(std::chrono::steady_clock::time_point, now, (), (const, override));
};

class TestableBinanceWebSocketClient : public BinanceWebSocketClient
{
public:
    TestableBinanceWebSocketClient(std::unique_ptr<IWebSocketSession> ws,
                                   std::unique_ptr<IMessageSink> sink,
                                   std::unique_ptr<IClock> clock)
        : BinanceWebSocketClient(std::move(ws), std::move(sink), std::move(clock))
    {
    }
};

TEST(BinanceClientTests, PushesMessagesToQueue)
{
    auto ws = std::make_unique<MockWebSocket>();
    MockWebSocket *ws_ptr = ws.get(); // Keep a raw pointer for EXPECT_CALL

    auto sink = std::make_unique<MockSink>();
    MockSink *sink_ptr = sink.get();
    auto clock = std::make_unique<MockClock>();
    MockClock *clock_ptr = clock.get();
    TestableBinanceWebSocketClient client(
        std::unique_ptr<IWebSocketSession>(std::move(ws)),
        std::unique_ptr<IMessageSink>(std::move(sink)),
        std::unique_ptr<IClock>(std::move(clock)));

    std::thread t([&]
                  { client.run(); });
    EXPECT_CALL(*clock_ptr, now())
        .WillRepeatedly(Return(std::chrono::steady_clock::now()));

    EXPECT_CALL(*sink_ptr, push(_))
        .WillRepeatedly(Return());

    EXPECT_CALL(*ws_ptr, close())
        .Times(0);

    EXPECT_CALL(*ws_ptr, connect(_, _, _))
        .Times(1);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    Shutdown::signal();

    t.join();
}
