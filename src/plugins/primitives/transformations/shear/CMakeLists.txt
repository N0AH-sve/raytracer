# CMakeLists.txt for the shear transformation plugin

add_library(raytracer_shear STATIC
    Shear.cpp
    Shear.hpp
)

target_include_directories(raytracer_shear PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_shear raytracer_transformations)
