#pragma once

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/websocket.hpp>

#include <chrono>
#include <string>

class BinanceWebSocketClient
{
public:
    BinanceWebSocketClient();
    void run();

private:
    void connect();
    void read_loop();
    void reconnect();
    void check_heartbeat();

private:
    boost::asio::io_context ioc_;
    boost::asio::ssl::context ssl_ctx_;
    boost::asio::ip::tcp::resolver resolver_;

    std::unique_ptr<
        boost::beast::websocket::stream<
            boost::asio::ssl::stream<
                boost::asio::ip::tcp::socket>>>
        ws_;

    boost::beast::flat_buffer buffer_;

    std::chrono::steady_clock::time_point last_msg_;
};