/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_camera
*/

#include "parsing/FileParsing.hpp"
#include "parsing/LibData.hpp"
#include "plugins/camera/OriginPOV.hpp"
#include "plugins/camera/Screen.hpp"
#include <criterion/criterion.h>

std::string filepath3 = "tests/scenes_tests/test.cfg";

Test(camera, create_camera) {
    auto libData = Raytracer::data::FileParsing(filepath3).parseFile();
    auto cameraData = libData.at(0).data();

    cr_assert_eq(cameraData.name, "camera");
}

Test(camera, camera_parameters) {
    auto libData = Raytracer::data::FileParsing(filepath3).parseFile();
    auto cameraData = libData.at(0).data().parameters.at(0);

    cr_assert_eq(cameraData.parameters.size(), 4);
    cr_assert_eq(cameraData.parameters.at(0).name, "resolution");
    cr_assert_eq(cameraData.parameters.at(1).name, "pos");
    cr_assert_eq(cameraData.parameters.at(2).name, "rotation");
    cr_assert_eq(cameraData.parameters.at(3).name, "fieldOfView");
}

Test(camera, camera_parameters_values) {
    auto libData = Raytracer::data::FileParsing(filepath3).parseFile();
    auto cameraData = libData.at(0).data().parameters.at(0);

    auto position = cameraData.parameters.at(1);
    auto rotation = cameraData.parameters.at(2);
    auto resolution = cameraData.parameters.at(0);
    auto fov = cameraData.parameters.at(3);

    cr_assert_eq(position.parameters.size(), 3);
    cr_assert_eq(position.parameters.at(0).name, "x");
    cr_assert_eq(std::get<double>(position.parameters.at(0).value), 0.0);
    cr_assert_eq(rotation.parameters.size(), 3);
    cr_assert_eq(rotation.parameters.at(0).name, "x");
    cr_assert_eq(std::get<double>(rotation.parameters.at(0).value), 0.0);
    cr_assert_eq(resolution.parameters.size(), 2);
    cr_assert_eq(resolution.parameters.at(0).name, "width");
    cr_assert_eq(std::get<int>(resolution.parameters.at(0).value), 1920);
    cr_assert_eq(std::get<double>(fov.value), 72.0);
}

Test(camera, create_camera_object) {
    auto libData = Raytracer::data::FileParsing(filepath3).parseFile();
    auto cameraData = libData.at(0).data();
    Raytracer::plugin::Screen camera(libData.at(0).data().parameters.at(0));
    Raytracer::plugin::OriginPOV origin(libData.at(0).data().parameters.at(1));

    cr_assert_eq(origin.pos().data[0][0], 0.0);
    cr_assert_eq(camera.fov(), 72.0);
    cr_assert_eq(camera.resolution().first, 1920);
    cr_assert_eq(camera.resolution().second, 1080);
    cr_assert_eq(camera.rotation().data[0][0], 0.0);
}