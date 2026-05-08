# CMakeLists.txt for the translation transformation plugin

add_library(raytracer_translation STATIC
    Translation.cpp
    Translation.hpp
)

target_include_directories(raytracer_translation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_translation raytracer_transformations)
