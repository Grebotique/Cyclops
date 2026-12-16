include(FetchContent)

cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME cyclops)
# Define project name
project(${PROJECT_NAME})

set(USE_SYSTEM_OPENCV 1)

# OpenCV
include("cmake/opencv.txt")

set(OpenGL_GL_PREFERENCE GLVND)
# OpenGL
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)

# Json
add_subdirectory("thirdparty/json")

# base64
add_subdirectory("thirdparty/base64")
add_subdirectory("thirdparty/CyclopsTransport")

find_package(Protobuf REQUIRED)

add_subdirectory("proto")
message(STATUS "Protobuf include directories : ${PROTOLIB_INCLUDE_DIRS}")

include("cmake/aruco2.txt")

set(INCLUDES "include")

# Imgui files
include("cmake/imgui.txt")

# Extra compiler options
add_compile_options(-Wall -Wextra -Wpedantic)

message(STATUS "include directories : ${INCLUDES}")

include_directories(
	${INCLUDES}
	${OPENGL_INCLUDE_DIRS}
	${GLUT_INCLUDE_DIRS}
	${GLEW_INCLUDE_DIRS}
	${imguifolders})

file(GLOB_RECURSE SOURCES "source/*.cpp")
file(GLOB_RECURSE SOURCESCC "source/*.cc")
set(SOURCES ${SOURCES} ${SOURCESCC} ${imguisource} ${PROTO_SOURCE})
message(STATUS "Source files : ${SOURCES}")
add_executable(${PROJECT_NAME} ${SOURCES})


#message(STATUS "Sources found : ${SOURCES}")

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 17)
#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")

target_link_libraries(${PROJECT_NAME} 
	PRIVATE ${OpenCV_LIBS} 
	PRIVATE stdc++fs
	PRIVATE ${OPENGL_LIBRARIES} 
	PRIVATE glfw
	PRIVATE GLEW::glew
	PRIVATE glm::glm
	PRIVATE assimp
	PRIVATE nlohmann_json::nlohmann_json
	PRIVATE CyclopsTransport
	PRIVATE base64
	PRIVATE protobuf::libprotobuf-lite
	PRIVATE protoLib
	PRIVATE aruco2
)