cmake_minimum_required(VERSION 4.4)

project(distortion-engine
		VERSION 0.1.0
		LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
		imgui-glfw-glad-glm
		GIT_REPOSITORY https://github.com/cmmw/imgui-glfw-glad-glm.git
		GIT_TAG master
)

set(IGG_GLAD_GL_VERSION 3.3 CACHE STRING "")

FetchContent_MakeAvailable(imgui-glfw-glad-glm)

add_executable(distortion-engine
		src/main.cpp
)

target_link_libraries(distortion-engine
		PRIVATE
		glfw
		glad
		glm
)
