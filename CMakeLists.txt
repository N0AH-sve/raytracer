cmake_minimum_required(VERSION 3.28)

set(NAME "raytracer")

project(
  ${NAME}
  VERSION 1.0.0
  LANGUAGES CXX
)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Common sources shared across the main binary, plugins, and tests
set(COMMON_SOURCES
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/Core.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/FileParsing.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_SOURCE_DIR}/src/Camera.cpp
    ${CMAKE_SOURCE_DIR}/src/Render.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/Plugins.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/AIntegrator.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/ClassicIntegrator.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/PathIntegrator.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/LinearAccelerator.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/BVHLeaf.cpp
    ${CMAKE_SOURCE_DIR}/src/raytrace/BVHAccelerator.cpp
)

enable_testing()

add_subdirectory(src)
add_subdirectory(src/plugins)
add_subdirectory(tests)