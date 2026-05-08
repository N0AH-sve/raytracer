# CMakeLists.txt for the rotation transformation plugin

add_library(raytracer_rotation STATIC
    Rotation.cpp
    Rotation.hpp
)

target_include_directories(raytracer_rotation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_rotation raytracer_transformations)
