#pragma once

#include "websocket_session.hpp"
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/websocket.hpp>

class BeastWebSocketSession : public IWebSocketSession
{
public:
    explicit BeastWebSocketSession();

    void connect(const std::string &host,
                 const std::string &port,
                 const std::string &target) override;

    void read(std::string& out) override;
    void close() override;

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
};
