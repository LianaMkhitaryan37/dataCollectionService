add_library(aggregator
    aggregator.cpp
    stats.cpp
)

target_include_directories(aggregator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)