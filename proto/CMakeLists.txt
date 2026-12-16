

find_package(Protobuf REQUIRED)
INCLUDE_DIRECTORIES(${PROTOBUF_INCLUDE_DIR})
PROTOBUF_GENERATE_CPP(PROTO_SRC PROTO_HDRS gd_ocv.proto)
SET_SOURCE_FILES_PROPERTIES(PROTO_SRC PROTO_HDRS PROPERTIES GENERATED TRUE)
get_filename_component(PROTO_HDRS_DIR ${PROTO_HDRS} DIRECTORY)
add_library(protoLib STATIC ${PROTO_SRC} ${PROTO_HDRS})
target_include_directories(protoLib PUBLIC $<BUILD_INTERFACE:${PROTO_HDRS_DIR}> ${PROTOBUF_INCLUDE_DIR})

message(STATUS "Protobuf source files : ${PROTO_SRC}")
message(STATUS "Protobuf header files : ${PROTO_HDRS}")
message(STATUS "Protobuf header directory : ${PROTO_HDRS_DIR}")