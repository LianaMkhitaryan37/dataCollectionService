add_library(utils
    system_clock.cpp
    stream_target_builder.cpp
)

target_include_directories(aggregator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)