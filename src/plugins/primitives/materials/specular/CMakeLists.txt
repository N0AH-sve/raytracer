add_library(raytracer_specular SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Specular.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SpecularEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_specular PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_specular PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
