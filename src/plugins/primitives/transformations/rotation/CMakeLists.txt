add_library(raytracer_rotation SHARED
    Rotation.cpp
    Rotation.hpp
    RotationEntry.cpp
)
target_include_directories(raytracer_rotation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_rotation raytracer_transformations)
set_target_properties(raytracer_rotation PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/transformations/"
)