file(GLOB TEST_SOURCES "*.cpp")

add_executable(unit_tests ${TEST_SOURCES})

add_library(simulator
    helpers/MarketSimulator.cpp
)

target_include_directories(aggregator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(unit_tests PRIVATE
    trade_parser
    network
    aggregator
    config_loader
    utils
    simulator
    GTest::gtest
    GTest::gmock
    GTest::gtest_main
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(unit_tests)