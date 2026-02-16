cmake_minimum_required(VERSION 3.22)
project(Sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
add_subdirectory(${CMAKE_SOURCE_DIR}/../shared ${CMAKE_BINARY_DIR}/shared_build)

add_executable(sim src/sim.cpp)

target_link_libraries(sim PRIVATE motionsim_proto)
