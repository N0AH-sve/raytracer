add_library(raytracer_shear SHARED
    Shear.cpp
    Shear.hpp
    ShearEntry.cpp
)
target_include_directories(raytracer_shear PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_shear raytracer_transformations)
set_target_properties(raytracer_shear PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/transformations/"
)