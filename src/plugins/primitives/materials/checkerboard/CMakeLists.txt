add_library(raytracer_checkerboard SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Checkerboard.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CheckerboardEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_checkerboard PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_checkerboard PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
