add_library(raytracer_mobius SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Mobius.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MobiusEntry.cpp
)

set_target_properties(raytracer_mobius PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/shapes/"
)

target_include_directories(raytracer_mobius PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
