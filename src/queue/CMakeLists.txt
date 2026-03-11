add_library(queue_manager
    queue_manager.cpp
    queue_sink.cpp
)

target_link_libraries(queue_manager
    PUBLIC
        Boost::boost
)