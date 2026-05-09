# CMakeLists.txt for the scale transformation plugin

add_library(raytracer_scale STATIC
    Scale.cpp
    Scale.hpp
)

target_include_directories(raytracer_scale PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_scale raytracer_transformations)
