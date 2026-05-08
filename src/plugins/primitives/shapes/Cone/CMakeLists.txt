add_library(raytracer_cones SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Cone.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ConeEntry.cpp
)

set_target_properties(raytracer_cones PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_cones PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
