add_library(raytracer_refraction SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Refraction.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RefractionEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_refraction PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_refraction PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
