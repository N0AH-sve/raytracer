add_library(raytracer_translation SHARED
    Translation.cpp
    Translation.hpp
    TranslationEntry.cpp
)
target_include_directories(raytracer_translation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_translation raytracer_transformations)
set_target_properties(raytracer_translation PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/transformations/"
)