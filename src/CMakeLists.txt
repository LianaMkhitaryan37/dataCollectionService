# executable
add_executable(data_collector
    main.cpp
)

add_library(trade_parser
    parsing/trade_parser.cpp
)

add_library(core
    core/runner.cpp
)

add_subdirectory(aggregator)
add_subdirectory(network)
add_subdirectory(utils)
add_subdirectory(queue)
add_subdirectory(configs)
# dependencies
find_package(Boost REQUIRED)
find_package(rapidjson REQUIRED)
find_package(OpenSSL REQUIRED)


target_link_libraries(config_loader
    PUBLIC
        rapidjson
)
        

target_link_libraries(network
    PUBLIC
        config_loader
        utils
        queue_manager
)

target_link_libraries(core
    PUBLIC
        network
        aggregator
        utils
)

target_link_libraries(trade_parser
    PUBLIC
        rapidjson
)

target_link_libraries(data_collector
    PRIVATE
        trade_parser
        core
)


target_include_directories(trade_parser
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)