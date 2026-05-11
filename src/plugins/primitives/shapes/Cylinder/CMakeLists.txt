add_library(raytracer_cylinders SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Cylinder.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CylinderEntry.cpp
)

set_target_properties(raytracer_cylinders PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_cylinders PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
