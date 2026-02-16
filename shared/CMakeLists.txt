cmake_minimum_required(VERSION 3.22)
project(shared_proto NONE)

find_package(Protobuf REQUIRED)

set(PROTO_DIR ${CMAKE_CURRENT_SOURCE_DIR}/proto)
set(PROTO_FILE ${PROTO_DIR}/motionsim.proto)

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILE})

# Add conversion helper source so conversions are available where motionsim_proto is linked
set(CONVERT_SRC ${CMAKE_CURRENT_SOURCE_DIR}/convert_proto.cpp)

add_library(motionsim_proto STATIC ${PROTO_SRCS} ${PROTO_HDRS} ${CONVERT_SRC})

target_include_directories(motionsim_proto PUBLIC ${CMAKE_CURRENT_BINARY_DIR} ${Protobuf_INCLUDE_DIRS})
target_link_libraries(motionsim_proto PUBLIC ${Protobuf_LIBRARIES})
target_include_directories(motionsim_proto PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

set_target_properties(motionsim_proto PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
