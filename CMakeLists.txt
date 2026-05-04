cmake_minimum_required(VERSION 3.28)

set(NAME "raytracer")

project(
  ${NAME}
  VERSION 1.0.0
  LANGUAGES CXX
)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/../plugins/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

set(COMMON_SOURCES
    src/AObject.cpp
    src/Core.cpp
    src/FileParsing.cpp
    src/LibData.cpp
    src/exception/Exception.cpp
    src/Camera.cpp
    src/Render.cpp
    src/plugins/Plugins.cpp
    src/utils/Color.cpp
)

set(PRIMITIVES_CLASS_SOURCES
    src/plugins/primitives/PrimitivesPlugin.cpp
)

set(CAMERA_CLASS_SOURCES
    src/plugins/camera/OriginPOV.cpp
    src/plugins/camera/Screen.cpp
    src/plugins/camera/CameraPlugin.cpp
)

add_library(raytracer_primitives SHARED
    ${PRIMITIVES_CLASS_SOURCES}
    src/AObject.cpp
    src/plugins/Plugins.cpp
    src/exception/Exception.cpp
    src/plugins/primitives/PrimitivesEntry.cpp
)

add_library(raytracer_lights SHARED
        src/plugins/lights/ILight.hpp
        src/plugins/lights/LightPlugin.hpp
        src/plugins/lights/LightPlugin.cpp
        src/plugins/lights/LightFactory.hpp
        src/plugins/lights/LightFactory.cpp
        src/plugins/lights/LightType/DirectionalLight.cpp
        src/plugins/lights/LightType/DirectionalLight.hpp
        src/plugins/lights/LightType/PointLight.cpp
        src/plugins/lights/LightType/PointLight.hpp
        src/plugins/lights/LightType/CircleSpotLight.cpp
        src/plugins/lights/LightType/CircleSpotLight.hpp
        src/plugins/lights/LightType/SquareSpotLight.cpp
        src/plugins/lights/LightType/SquareSpotLight.hpp
        src/plugins/lights/LightType/AmbientLight.cpp
        src/plugins/lights/LightType/AmbientLight.hpp
        src/plugins/lights/ALight.hpp
        src/plugins/lights/ALight.cpp
        src/AObject.cpp
        src/exception/Exception.cpp
        src/LibData.cpp
)

target_include_directories(raytracer_primitives PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

target_include_directories(raytracer_lights PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
)

add_library(raytracer_camera SHARED
    ${CAMERA_CLASS_SOURCES}
    src/AObject.cpp
    src/plugins/camera/CameraEntry.cpp
)

target_include_directories(raytracer_camera PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/../plugins/shapes/")


add_library(raytracer_spheres SHARED
    src/plugins/primitives/shapes/Sphere/Sphere.cpp
    src/LibData.cpp
    src/AObject.cpp
    src/exception/Exception.cpp
    src/plugins/primitives/shapes/Sphere/SphereEntry.cpp
)

add_library(raytracer_torus SHARED
        src/plugins/primitives/shapes/Torus/Torus.cpp
        src/LibData.cpp
        src/AObject.cpp
        src/exception/Exception.cpp
        src/plugins/primitives/shapes/Torus/Torus.hpp
        src/plugins/primitives/shapes/Torus/EntrypointTorus.cpp
)

target_include_directories(raytracer_spheres PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

add_library(raytracer_cones SHARED
    src/plugins/primitives/shapes/Cone/Cone.cpp
    src/LibData.cpp
    src/AObject.cpp
    src/exception/Exception.cpp
    src/plugins/primitives/shapes/Cone/ConeEntry.cpp
)

target_include_directories(raytracer_cones PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

add_library(raytracer_cylinders SHARED
    src/plugins/primitives/shapes/Cylinder/Cylinder.cpp
    src/LibData.cpp
    src/AObject.cpp
    src/exception/Exception.cpp
    src/plugins/primitives/shapes/Cylinder/CylinderEntry.cpp
)

target_include_directories(raytracer_cylinders PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/../plugins/materials/")

add_library(raytracer_flat_color SHARED
    src/plugins/primitives/materials/flat_color/FlatColor.cpp
    src/plugins/primitives/materials/flat_color/FlatColorEntry.cpp
    src/utils/Color.cpp
)

target_include_directories(raytracer_flat_color PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

add_library(raytracer_metallic SHARED
    src/plugins/primitives/materials/metallic/Metallic.cpp
    src/plugins/primitives/materials/metallic/MetallicEntry.cpp
    src/utils/Color.cpp
)

target_include_directories(raytracer_metallic PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)


add_executable(${NAME}
    src/main.cpp
    ${COMMON_SOURCES}
        src/plugins/primitives/shapes/Torus/Torus.cpp
        src/plugins/primitives/shapes/Torus/Torus.hpp
)

target_link_libraries(${NAME} PRIVATE
    dl
    config++
)

target_include_directories(${NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

add_custom_command(
  TARGET ${NAME}
  POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}>
          ${CMAKE_SOURCE_DIR}/${NAME}
  COMMENT "Copying ${NAME} binary to root repository..."
)

enable_testing()

find_library(CRITERION_LIB criterion REQUIRED)

add_executable(unit_tests
    tests/tests_LibData.cpp
    tests/tests_core.cpp
    tests/primitives/tests_primitives.cpp
    tests/primitives/tests_cone.cpp
    tests/primitives/tests_sphere.cpp
    tests/primitives/tests_cylinder.cpp
    tests/tests_plugins.cpp
    tests/tests_camera.cpp
    ${COMMON_SOURCES}
    ${PRIMITIVES_CLASS_SOURCES}
    ${CAMERA_CLASS_SOURCES}
    src/plugins/primitives/shapes/Sphere/Sphere.cpp
    src/plugins/primitives/shapes/Cone/Cone.cpp
    src/plugins/primitives/shapes/Cylinder/Cylinder.cpp
    src/plugins/primitives/materials/flat_color/FlatColor.cpp
)

target_include_directories(unit_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(unit_tests PRIVATE
    ${CRITERION_LIB}
    config++
    dl
)

if(ENABLE_COVERAGE)
    foreach(target
        unit_tests
        raytracer_primitives
        raytracer_lights
        raytracer_camera
        raytracer_spheres
        raytracer_cones
        raytracer_cylinders
    )
        target_compile_options(${target} PRIVATE --coverage -O0 -g)
        target_link_options(${target} PRIVATE --coverage)
    endforeach()
endif()
find_program(GCOVR_PATH gcovr)

if(ENABLE_COVERAGE AND GCOVR_PATH)
    add_custom_target(coverage
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        COMMAND ${GCOVR_PATH} -r ${CMAKE_SOURCE_DIR} ${CMAKE_BINARY_DIR}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DEPENDS unit_tests
    )
endif()

add_test(NAME unit_tests COMMAND unit_tests)
set_tests_properties(unit_tests PROPERTIES
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)