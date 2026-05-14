add_library(raytracer_perlin SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Perlin.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PerlinEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_perlin PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_perlin PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
