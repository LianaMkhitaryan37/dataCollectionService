#include <boost/beast/websocket.hpp>
#include <boost/beast/core.hpp>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>

#include <chrono>
#include <iostream>
#include <thread>

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>

#include <iostream>
#include <thread>

#include "../queue/queue_manager.hpp"
#include "websocket_client.hpp"

namespace net   = boost::asio;
namespace ssl   = net::ssl;
namespace ws    = boost::beast::websocket;
namespace beast = boost::beast;
using tcp       = net::ip::tcp;

using namespace std::chrono_literals;

static constexpr const char* HOST = "stream.binance.com";
static constexpr const char* PORT = "9443";
static constexpr const char* TARGET = "/stream?streams=btcusdt@trade/ethusdt@trade";

BinanceWebSocketClient::BinanceWebSocketClient()
    : ssl_ctx_(ssl::context::tlsv12_client),
      resolver_(ioc_)
{
    ssl_ctx_.set_default_verify_paths();
}

void BinanceWebSocketClient::run()
{
    while (true)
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
    ws_ = std::make_unique<
        ws::stream<ssl::stream<tcp::socket>>>(ioc_, ssl_ctx_);

    auto results = resolver_.resolve(HOST, PORT);

    net::connect(ws_->next_layer().next_layer(),
                 results.begin(),
                 results.end());

    // TLS SNI (important for Binance)
    if(!SSL_set_tlsext_host_name(
        ws_->next_layer().native_handle(), HOST))
    {
        throw std::runtime_error("SNI setup failed");
    }

    ws_->next_layer().handshake(ssl::stream_base::client);

    ws_->set_option(ws::stream_base::timeout::suggested(
        beast::role_type::client));

    ws_->set_option(ws::stream_base::decorator(
        [](ws::request_type& req)
        {
            req.set(beast::http::field::user_agent,
                    "market-data-service");
        }));

    ws_->handshake(HOST, TARGET);

    ws_->binary(false);
    ws_->read_message_max(64 * 1024 * 1024);
    last_msg_ = std::chrono::steady_clock::now();
}

void BinanceWebSocketClient::read_loop()
{
    while (true)
    {
        ws_->read(buffer_);

        last_msg_ = std::chrono::steady_clock::now();

        std::string msg(
            static_cast<const char*>(buffer_.data().data()),
            buffer_.size());
        std::cout << msg <<std::endl;
        // push to queue / parser
        auto& rawQueue = QueueManager::instance().rawQueue();

        rawQueue.push(msg);

        buffer_.consume(buffer_.size());

        check_heartbeat();
    }
}

void BinanceWebSocketClient::check_heartbeat()
{
    auto now = std::chrono::steady_clock::now();

    if (now - last_msg_ > 30s)
    {
        throw std::runtime_error("heartbeat timeout");
    }
}

void BinanceWebSocketClient::reconnect()
{
    ws_.reset();

    std::this_thread::sleep_for(2s);
}
