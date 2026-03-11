#include <iostream>

#include "../queue/queue_sink.hpp"
#include "../configs/config_loader.hpp"
#include "../utils/shut_down.hpp"
#include "../utils/stream_target_builder.hpp"
#include "../utils/clock.hpp"
#include "beast_websocket_session.hpp"
#include "websocket_client.hpp"

namespace net   = boost::asio;
namespace ssl   = net::ssl;
namespace ws    = boost::beast::websocket;
namespace beast = boost::beast;
using tcp       = net::ip::tcp;

using namespace std::chrono_literals;

namespace {
 constexpr const char* HOST = "stream.binance.com";
 constexpr const char* PORT = "9443";
}

BinanceWebSocketClient::BinanceWebSocketClient()
    : _ws(std::make_unique<BeastWebSocketSession>()),
      _sink(std::make_unique<QueueSink>()),
      _clock(std::make_unique<SystemClock>())
{
}

BinanceWebSocketClient::~BinanceWebSocketClient() = default;

BinanceWebSocketClient::BinanceWebSocketClient(
        std::unique_ptr<IWebSocketSession> ws,
        std::unique_ptr<IMessageSink> sink,
        std::unique_ptr<IClock> clock)
    : _ws(std::move(ws)),
      _sink(std::move(sink)),
      _clock(std::move(clock))
{
}

void BinanceWebSocketClient::run()
{
    while (!Shutdown::requested())
    {
        try
        {
            connect();
            read_loop();
        }
        catch (const std::exception& e)
        {
            std::cerr << "[Network] " << e.what()
                      << " | reconnecting in 2s\n";

            reconnect();
        }
    }
}

void BinanceWebSocketClient::connect()
{
    const auto& streams =
        ConfigLoader::instance().tradingPairs();

    auto target = StreamTargetBuilder::build(streams);

    _ws->connect("stream.binance.com", "9443", target);

    _last_msg = _clock->now();
}

void BinanceWebSocketClient::read_loop()
{
    std::string msg;
    msg.reserve(4096);
    while (!Shutdown::requested())
    {
        _ws->read(msg);

        _last_msg = _clock->now();

        _sink->push(std::move(msg));

        check_heartbeat();
    }
}

void BinanceWebSocketClient::check_heartbeat()
{
    auto now = std::chrono::steady_clock::now();

    if (now - _last_msg > 30s)
    {
        throw std::runtime_error("heartbeat timeout");
    }
}

void BinanceWebSocketClient::reconnect()
{
    _ws->close();

    std::this_thread::sleep_for(2s);
}