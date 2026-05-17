enable_testing()

find_library(CRITERION_LIB criterion REQUIRED)

add_executable(unit_tests
    ${CMAKE_CURRENT_SOURCE_DIR}/tests_LibData.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tests_core.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/primitives/tests_primitives.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/primitives/tests_cone.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/primitives/tests_sphere.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/primitives/tests_cylinder.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/primitives/tests_fractal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tests_plugins.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tests_plugins_import.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tests_camera.cpp
    ${COMMON_SOURCES}
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/PrimitivesPlugin.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/camera/OriginPOV.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/camera/Screen.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/camera/CameraPlugin.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/shapes/Sphere/Sphere.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/shapes/Cone/Cone.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/shapes/Cylinder/Cylinder.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/shapes/Fractals/Fractal.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/materials/flat_color/FlatColor.cpp
    ${CMAKE_SOURCE_DIR}/src/plugins/primitives/transformations/ModelSceneGraph/Models.cpp
)

target_include_directories(unit_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(unit_tests PRIVATE
    ${CRITERION_LIB}
    config++
    dl
    ${SFML_LIBRARIES}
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
        raytracer_fractals
    )
        target_compile_options(${target} PRIVATE --coverage -O0 -g)
        target_link_options(${target} PRIVATE --coverage)
    endforeach()

    find_program(GCOVR_PATH gcovr)
    if(GCOVR_PATH)
        add_custom_target(coverage
            COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
            COMMAND ${GCOVR_PATH} -r ${CMAKE_SOURCE_DIR} ${CMAKE_BINARY_DIR}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            DEPENDS unit_tests
        )
    endif()
endif()

add_test(NAME unit_tests COMMAND unit_tests)
set_tests_properties(unit_tests PROPERTIES
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
