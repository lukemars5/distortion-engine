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

FetchContent_Declare(
		assimp
		GIT_REPOSITORY https://github.com/assimp/assimp.git
		GIT_TAG v5.4.3
)

set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(assimp)

FetchContent_Declare(
		json
		GIT_REPOSITORY https://github.com/nlohmann/json
		GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(json)

add_executable(distortion-engine
		src/main.cpp
		src/Window.cpp
		src/Engine.cpp
		src/Renderer.cpp
		src/Shader.cpp
		src/Camera.cpp
		src/Mesh.cpp
		src/Model.cpp
		src/Component.cpp
		src/Entity.cpp
		src/Transform.cpp
		src/MeshRenderer.cpp
		src/Scene.cpp
		src/ModelLoader.cpp
		src/Utilities.cpp
)

add_custom_target(CopyAssets
		COMMAND ${CMAKE_COMMAND} -E rm -rf
		"${CMAKE_CURRENT_BINARY_DIR}/assets"

		COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/assets"
		"${CMAKE_CURRENT_BINARY_DIR}/assets"

		COMMAND ${CMAKE_COMMAND} -E rm -rf
		"${CMAKE_CURRENT_BINARY_DIR}/shaders"

		COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/shaders"
		"${CMAKE_CURRENT_BINARY_DIR}/shaders"

		COMMENT "Cleaning and copying assets..."
)

add_dependencies(distortion-engine CopyAssets)

target_compile_definitions(distortion-engine PRIVATE GLFW_INCLUDE_NONE)

target_include_directories(distortion-engine
		PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
		${CMAKE_CURRENT_SOURCE_DIR}/external/include
)

target_link_libraries(distortion-engine
		PRIVATE
		glfw
		glad
		glm
		assimp::assimp
		nlohmann_json::nlohmann_json
)
