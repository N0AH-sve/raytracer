add_library(raytracer_flat_color SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/FlatColor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/FlatColorEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_flat_color PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_flat_color PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
