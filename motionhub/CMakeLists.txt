cmake_minimum_required(VERSION 3.22)
project(MotionHub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# Use centralized protobuf generation from shared/
add_subdirectory(${CMAKE_SOURCE_DIR}/../shared ${CMAKE_BINARY_DIR}/shared_build)

add_executable(motionhub src/main.cpp src/proto_test.cpp src/udp_sender.cpp)

# Link against the generated protobuf library exposed by shared/
target_link_libraries(motionhub PRIVATE motionsim_proto)
target_include_directories(motionhub PRIVATE ${CMAKE_SOURCE_DIR}/include)
