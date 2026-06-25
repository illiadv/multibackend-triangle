cmake_minimum_required(VERSION 3.15)
project(triangle VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

option(BUILD_WITH_GLFW "Build using GLFW backend" ON)
option(BUILD_WITH_SDL3 "Build using SDL3 backend" OFF)

if(BUILD_WITH_GLFW AND BUILD_WITH_SDL3)
    message(FATAL_ERROR "Please select only one windowing backend.")
endif()
if(NOT BUILD_WITH_GLFW AND NOT BUILD_WITH_SDL3)
    message(FATAL_ERROR "Please select at least one windowing backend.")
endif()

add_compile_options(-Wall -Wextra -Wuninitialized -Wmaybe-uninitialized)

add_executable(${PROJECT_NAME}
    src/core/renderer.cpp
    src/glad/gl.c
    src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

find_package(OpenGL REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
)

if (BUILD_WITH_GLFW)
    find_package(glfw3 3.3 REQUIRED)
    target_sources(${PROJECT_NAME} PRIVATE
	src/windowing/glfw_window.cpp
	src/windowing/glfw_window_factory.cpp
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
    message(STATUS "Configuring for GLFW backend")
endif()

if (BUILD_WITH_SDL3)
    find_package(SDL3 REQUIRED)
    target_sources(${PROJECT_NAME} PRIVATE
	src/windowing/sdl3_window.cpp
	src/windowing/sdl3_window_factory.cpp
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)
    message(STATUS "Configuring for GLFW backend")
endif()
