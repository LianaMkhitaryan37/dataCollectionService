# executable
add_executable(data_collector
    main.cpp
)

# network module
add_library(network
    network/websocket_client.cpp
)

add_library(trade_parser
    parsing/trade_parser.cpp
)

add_library(core
    core/runner.cpp
)

add_subdirectory(aggregator)
# dependencies
find_package(Boost REQUIRED)
find_package(rapidjson REQUIRED)
find_package(OpenSSL REQUIRED)

# link libraries
target_link_libraries(network
    PUBLIC
        Boost::boost
        rapidjson
        OpenSSL::SSL
        OpenSSL::Crypto
)

target_link_libraries(core
    PUBLIC
        network
        aggregator
)

target_link_libraries(trade_parser
    PUBLIC
        rapidjson
)

target_link_libraries(data_collector
    PRIVATE
        network
        trade_parser
        core
)



target_include_directories(trade_parser
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)