#include "beast_websocket_session.hpp"
#include <boost/asio/ssl.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>

namespace net = boost::asio;
namespace ssl = net::ssl;
namespace ws = boost::beast::websocket;
namespace beast = boost::beast;
using tcp = net::ip::tcp;

BeastWebSocketSession::BeastWebSocketSession()
    : ssl_ctx_(ssl::context::tlsv12_client)
    , resolver_(ioc_) { 
        ssl_ctx_.set_default_verify_paths(); 
}


void BeastWebSocketSession::connect(const std::string &host,
                                    const std::string &port,
                                    const std::string &target)
{
    ws_ = std::make_unique<
        ws::stream<ssl::stream<tcp::socket>>>(ioc_, ssl_ctx_);

    auto results = resolver_.resolve(host, port);

    net::connect(ws_->next_layer().next_layer(),
                 results.begin(),
                 results.end());

    // TLS SNI (important for Binance)
    if (!SSL_set_tlsext_host_name(
            ws_->next_layer().native_handle(), host.c_str()))
    {
        throw std::runtime_error("SNI setup failed");
    }

    ws_->next_layer().handshake(ssl::stream_base::client);

    ws_->set_option(ws::stream_base::timeout::suggested(
        beast::role_type::client));

    ws_->set_option(ws::stream_base::decorator(
        [](ws::request_type &req)
        {
            req.set(beast::http::field::user_agent,
                    "market-data-service");
        }));

    ws_->handshake(host.c_str(), target);

    ws_->binary(false);
    ws_->read_message_max(64 * 1024 * 1024);
}

void BeastWebSocketSession::read(std::string& out)
{
    ws_->read(buffer_);

    out.assign(
        static_cast<const char*>(buffer_.data().data()),
        buffer_.size());

    buffer_.consume(buffer_.size());
}

void BeastWebSocketSession::close()
{
    ws_.reset();
}