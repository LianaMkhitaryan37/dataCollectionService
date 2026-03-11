#pragma once

#include <memory>
#include <chrono>

class IWebSocketSession;
class IMessageSink;
class IClock;

class BinanceWebSocketClient
{
public:
    BinanceWebSocketClient();
    virtual ~BinanceWebSocketClient(); 

    void run();
protected:
    BinanceWebSocketClient(std::unique_ptr<IWebSocketSession> ws,
                           std::unique_ptr<IMessageSink> sink,
                           std::unique_ptr<IClock> clock);

private:
    void connect();
    void read_loop();
    void check_heartbeat();
    void reconnect();

private:
    std::unique_ptr<IWebSocketSession> _ws;
    std::unique_ptr<IMessageSink> _sink;
    std::unique_ptr<IClock> _clock;

    std::chrono::steady_clock::time_point _last_msg;
};