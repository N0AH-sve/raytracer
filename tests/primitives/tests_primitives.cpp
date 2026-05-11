/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_primitives
*/

#include "parsing/FileParsing.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/flat_color/FlatColor.hpp"
#include "plugins/primitives/shapes/Sphere/Sphere.hpp"
#include <criterion/criterion.h>

std::string filepath4 = "tests/scenes_tests/test.cfg";

Test(primitives, create_primitives) {
    auto libData = Raytracer::data::FileParsing(filepath4).parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
}

Test(primitives, create_sphere) {
    auto libData = Raytracer::data::FileParsing(filepath4).parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());
    cr_assert(sphere != nullptr);
}

Test(primitives, sphere_parameters) {
    auto libData = Raytracer::data::FileParsing(filepath4).parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());
    auto material = dynamic_cast<const Raytracer::plugin::FlatColor *>(so->material());
    cr_assert(sphere != nullptr);
    cr_assert_eq(sphere->pos().data[0][0], 60.0);
    cr_assert_eq(sphere->pos().data[1][0], 5.0);
    cr_assert_eq(sphere->pos().data[2][0], 40.0);
    cr_assert_eq(material->color().r(), 255);
    cr_assert_eq(material->color().g(), 64);
    cr_assert_eq(material->color().b(), 64);
}