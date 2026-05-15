add_library(raytracer_fractals SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Fractal.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/FractalEntry.cpp
)

set_target_properties(raytracer_fractals PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_fractals PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
