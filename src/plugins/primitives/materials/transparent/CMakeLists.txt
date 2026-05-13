add_library(raytracer_transparent SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Transparent.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TransparentEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_transparent PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_transparent PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
