add_library(raytracer_reflection SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Reflection.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ReflectionEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_reflection PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_reflection PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
