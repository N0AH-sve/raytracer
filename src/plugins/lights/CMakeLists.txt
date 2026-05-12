add_library(raytracer_lights SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/LightPlugin.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/DirectionalLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/PointLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/CircleSpotLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/SquareSpotLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/AmbientLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/LightType/AmbientOcclusionLight.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ALight.cpp
    ${CMAKE_SOURCE_DIR}/src/AObject.cpp
    ${CMAKE_SOURCE_DIR}/src/exception/Exception.cpp
    ${CMAKE_SOURCE_DIR}/src/parsing/LibData.cpp
)

set_target_properties(raytracer_lights PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/plugins/"
)

target_include_directories(raytracer_lights PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
