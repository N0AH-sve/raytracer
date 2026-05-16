add_library(raytracer_scale SHARED
    Scale.cpp
    Scale.hpp
    ScaleEntry.cpp
)
target_include_directories(raytracer_scale PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_scale raytracer_transformations)
set_target_properties(raytracer_scale PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/transformations/"
)