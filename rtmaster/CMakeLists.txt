cmake_minimum_required(VERSION 3.22)
project(RTMaster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# Use centralized protobuf generation from shared/
add_subdirectory(${CMAKE_SOURCE_DIR}/../shared ${CMAKE_BINARY_DIR}/shared_build)

add_executable(rtmaster src/main.cpp src/proto_test.cpp src/udp_receiver.cpp)

target_link_libraries(rtmaster PRIVATE motionsim_proto)
target_include_directories(rtmaster PRIVATE ${CMAKE_SOURCE_DIR}/include)
