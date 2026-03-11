cmake_minimum_required(VERSION 3.20)
project(data_collection_service)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Use modern CMakeDeps packages
find_package(Boost REQUIRED)
find_package(rapidjson REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(GTest REQUIRED)

add_subdirectory(src)
add_subdirectory(tests)

configure_file(${CMAKE_SOURCE_DIR}/config.json ${CMAKE_BINARY_DIR}/config.json COPYONLY)
enable_testing()