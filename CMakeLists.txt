include(FetchContent)

cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME cyclops)
# Define project name
project(${PROJECT_NAME})

set(USE_SYSTEM_OPENCV 1)

# OpenCV
if(${USE_SYSTEM_OPENCV})
	find_package(OpenCV 4.8 REQUIRED)
	message(STATUS "OpenCV library status:")
	message(STATUS "    config: ${OpenCV_DIR}")
	message(STATUS "    version: ${OpenCV_VERSION}")
	message(STATUS "    libraries: ${OpenCV_LIBS}")
	message(STATUS "    include path: ${OpenCV_INCLUDE_DIRS}")
	include_directories(${OPENCV_INCLUDE_DIRS})
else()
	# ---- Options you can tweak ----
	set(OPENCV_VERSION 4.13.0 CACHE STRING "OpenCV version")

	# Common OpenCV build options
	set(BUILD_LIST core,imgproc,highgui CACHE STRING "Modules to build")
	#set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libs")
	set(WITH_OPENGL OFF CACHE BOOL "Enable OpenGL")
	set(WITH_OPENMP OFF CACHE BOOL "Enable OpenMP")
	set(WITH_OPENCL OFF CACHE BOOL "Enable OpenCL")
	set(WITH_EIGEN OFF CACHE BOOL "Enable Eigen")
	set(ENABLE_FAST_MATH ON CACHE BOOL "Enable fast math")
	set(CUDA_GENERATION auto CACHE BOOL "CUDA GPU generation")
	set(WITH_TBB OFF CACHE BOOL "Enable TBB")
	set(WITH_IPP OFF CACHE BOOL "Enable IPP")

	set(OPENCV_ENABLE_NONFREE ON CACHE BOOL "Enable non-free")

	set(WITH_CUDA OFF CACHE BOOL "Enable CUDA")
	set(WITH_NVCUVID OFF CACHE BOOL "Enable NVCuvid")
	set(WITH_CUBLAS OFF CACHE BOOL "Enable CuBLAS")
	set(CUDA_FAST_MATH OFF CACHE BOOL "Enable CUDA fast math")
	set(WITH_CUDNN OFF CACHE BOOL "Enable CuDNN")
	set(OPENCV_DNN_CUDA OFF CACHE BOOL "Enable DNN CUDA")

	set(WITH_V4L ON CACHE BOOL "Enable V4L")
	set(WITH_LIBV4L ON CACHE BOOL "Enable LibV4L")
	set(WITH_FFMPEG ON CACHE BOOL "Enable FFMpeg")
	set(WITH_GSTREAMER ON CACHE BOOL "Enable GStreamer")
	set(WITH_1394 OFF CACHE BOOL "Enable Firewire")

	set(HIGHGUI_ENABLE_PLUGINS OFF CACHE BOOL "Enable Highgui plugins")
	set(WITH_QT OFF CACHE BOOL "Enable Qt")
	set(WITH_GTK OFF CACHE BOOL "Enable GTK")
	set(WITH_GTK_2_X OFF CACHE BOOL "Enable GTK2.x")
	set(WITH_VTK OFF CACHE BOOL "Enable VTK")

	set(BUILD_opencv_python2 OFF CACHE BOOL "Build Python2")
	set(BUILD_opencv_python3 OFF CACHE BOOL "Build Python3")
	set(BUILD_JAVA OFF CACHE BOOL "Build Java")
	set(BUILD_opencv_apps OFF CACHE BOOL "Build apps")

	set(INSTALL_C_EXAMPLES OFF CACHE BOOL "Install C examples")
	set(INSTALL_PYTHON_EXAMPLES OFF CACHE BOOL "Install Python examples")

	set(BUILD_TESTS OFF CACHE BOOL "Build tests")
	set(BUILD_PERF_TESTS OFF CACHE BOOL "Build perf tests")
	set(BUILD_EXAMPLES OFF CACHE BOOL "Build examples")

	# ---- Fetch OpenCV ----
	FetchContent_Declare(
		opencv
		GIT_REPOSITORY https://github.com/opencv/opencv.git
		GIT_TAG        ${OPENCV_VERSION}
	)

	# Optional: contrib modules
	if(OFF)
		FetchContent_Declare(
			opencv_contrib
			GIT_REPOSITORY https://github.com/opencv/opencv_contrib.git
			GIT_TAG        ${OPENCV_VERSION}
		)
		FetchContent_MakeAvailable(opencv opencv_contrib)
		# ---- Apply OpenCV-specific CMake args ----
		# These must be set BEFORE OpenCV is configured
		set(OPENCV_EXTRA_MODULES_PATH
			${opencv_contrib_SOURCE_DIR}/modules
			CACHE PATH "Path to opencv_contrib modules"
		)
	else()
		FetchContent_MakeAvailable(opencv)
	endif()
endif()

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

set(INCLUDES "include")

# Imgui files
set(imguiroot ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/imgui)
set(imguifolders ${imguiroot} ${imguiroot}/backends)

set(imguisource ${imguiroot}/imgui.cpp ${imguiroot}/imgui_tables.cpp ${imguiroot}/imgui_widgets.cpp ${imguiroot}/imgui_draw.cpp ${imguiroot}/imgui_demo.cpp)
set(imguisource ${imguisource} ${imguiroot}/backends/imgui_impl_glfw.cpp ${imguiroot}/backends/imgui_impl_opengl3.cpp)

add_compile_definitions(IMGUI_USER_CONFIG="Visualisation/imguiconfig.hpp")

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
)