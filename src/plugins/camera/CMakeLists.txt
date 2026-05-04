add_library(raytracer_camera SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/OriginPOV.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Screen.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CameraPlugin.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CameraEntry.cpp
)

set_target_properties(raytracer_camera PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/"
)

target_include_directories(raytracer_camera PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
