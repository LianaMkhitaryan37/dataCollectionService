add_library(network
    websocket_client.cpp
    beast_websocket_session.cpp
)

# link libraries
target_link_libraries(network
    PUBLIC
        Boost::boost
        rapidjson
        OpenSSL::SSL
        OpenSSL::Crypto
)