#
# CMakeLists.txt for transformation plugins
#

add_library(raytracer_transformations INTERFACE)
target_include_directories(raytracer_transformations INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

add_subdirectory(translation)
# add_subdirectory(rotation)
# add_subdirectory(scale)
# add_subdirectory(shear)
# add_subdirectory(matrix)
