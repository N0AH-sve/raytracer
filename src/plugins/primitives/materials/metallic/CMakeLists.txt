add_library(raytracer_metallic SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/Metallic.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MetallicEntry.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Color.cpp
)

set_target_properties(raytracer_metallic PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/materials/"
)

target_include_directories(raytracer_metallic PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
