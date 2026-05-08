add_library(raytracer_planes SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Plane.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PlaneEntry.cpp
)

set_target_properties(raytracer_planes PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_planes PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
