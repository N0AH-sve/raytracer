add_library(raytracer_torus SHARED

        ${CMAKE_CURRENT_SOURCE_DIR}/Torus.cpp
        ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
        ${CMAKE_SOURCE_DIR}/src/AObject.cpp
        ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/Torus.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/EntrypointTorus.cpp
)

set_target_properties(raytracer_torus PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_torus PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)
