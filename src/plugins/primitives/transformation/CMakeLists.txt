#
# CMakeLists.txt for transformation plugins
#

add_subdirectory(translation)
add_subdirectory(rotation)
add_subdirectory(scale)
add_subdirectory(shear)
add_subdirectory(matrix)

set(TRANSFORMATION_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/ATransformation.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ITransformation.hpp
)

# Optionally, you can add a library target for all transformations (header-only)
add_library(raytracer_transformations INTERFACE)
target_include_directories(raytracer_transformations INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
