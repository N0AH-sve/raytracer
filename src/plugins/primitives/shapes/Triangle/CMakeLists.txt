# ── Plugin Triangle ─────────────────────────────────────────────────────────
add_library(raytracer_triangle SHARED
        ${CMAKE_CURRENT_SOURCE_DIR}/Triangle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/Triangle.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/ATriangle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/ATriangle.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/EntrypointTriangle.cpp
        ${CMAKE_SOURCE_DIR}/src/LibData.cpp
        ${CMAKE_SOURCE_DIR}/src/AObject.cpp
        ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
)

set_target_properties(raytracer_triangle PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_triangle PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

# ── Plugin OBJShape ──────────────────────────────────────────────────────────
add_library(raytracer_obj SHARED
        ${CMAKE_CURRENT_SOURCE_DIR}/OBJShape.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/OBJShape.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/ATriangle.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/ATriangle.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/OBJEntrypoint.cpp
        ${CMAKE_SOURCE_DIR}/src/LibData.cpp
        ${CMAKE_SOURCE_DIR}/src/AObject.cpp
        ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
)

set_target_properties(raytracer_obj PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_obj PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)