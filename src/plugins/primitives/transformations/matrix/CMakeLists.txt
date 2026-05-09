# CMakeLists.txt for the matrix transformation plugin

add_library(raytracer_matrix_transformation STATIC
    MatrixTransformation.cpp
    MatrixTransformation.hpp
)

target_include_directories(raytracer_matrix_transformation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_matrix_transformation raytracer_transformations)
