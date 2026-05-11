/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_LibData
*/

#include "parsing/FileParsing.hpp"
#include "parsing/LibData.hpp"
#include <criterion/criterion.h>
#include <string>

std::string filePath = "tests/scenes_tests/test.cfg";

Test(LibData, parseDataSize) {
    auto libData = Raytracer::data::FileParsing(filePath).parseFile();

    cr_assert_eq(libData.size(), 3);
}

Test(LibData, parseLibData) {
    auto libData = Raytracer::data::FileParsing(filePath).parseFile();

    cr_assert_eq(libData.at(0).data().name, "camera");
    cr_assert_eq(libData.at(1).data().name, "primitives");
    cr_assert_eq(libData.at(2).data().name, "lights");
}

Test(LibData, parseLibDataParameters) {
    auto libData = Raytracer::data::FileParsing(filePath).parseFile();

    cr_assert_eq(libData.at(1).data().parameters.size(), 2);
    cr_assert_eq(libData.at(1).data().parameters.at(0).name, "spheres");
    cr_assert_eq(libData.at(1).data().parameters.at(1).name, "planes");
}

Test(LibData, parseLibDataParametersValues) {
    auto libData = Raytracer::data::FileParsing(filePath).parseFile();
    auto data = libData.at(1).data().parameters.at(0);
    auto sphere = data.parameters.at(0).parameters.at(0);

    cr_assert_eq(data.parameters.size(), 2);
    cr_assert_eq(sphere.name, "pos");
    cr_assert_eq(sphere.parameters.size(), 3);
    cr_assert_eq(sphere.parameters.at(0).name, "x");
    cr_assert_eq(std::get<double>(sphere.parameters.at(0).value), 60.0);
}