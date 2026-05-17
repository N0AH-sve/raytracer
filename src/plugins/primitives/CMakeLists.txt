add_library(raytracer_primitives SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/PrimitivesPlugin.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/Plugins.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PrimitivesEntry.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/transformations/ModelSceneGraph/Models.cpp
)

set_target_properties(raytracer_primitives PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/"
)

target_include_directories(raytracer_primitives PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/transformations/ModelSceneGraph
)

add_subdirectory(shapes)
add_subdirectory(materials)
add_subdirectory(transformations)