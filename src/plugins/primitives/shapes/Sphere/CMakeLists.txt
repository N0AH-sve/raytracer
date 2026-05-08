add_library(raytracer_spheres SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Sphere.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SphereEntry.cpp
)

set_target_properties(raytracer_spheres PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_spheres PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
