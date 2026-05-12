add_library(raytracer_matrix_transformation SHARED
    MatrixTransformation.cpp
    MatrixTransformation.hpp
    MatrixTransformationEntry.cpp
)
target_include_directories(raytracer_matrix_transformation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_matrix_transformation raytracer_transformations)
set_target_properties(raytracer_matrix_transformation PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/transformations/"
)