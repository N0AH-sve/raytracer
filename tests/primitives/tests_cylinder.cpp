/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_cylinder
*/

#include "FileParsing.hpp"
#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/flat_color/FlatColor.hpp"
#include "plugins/primitives/shapes/Cylinder/Cylinder.hpp"
#include <criterion/criterion.h>

Test(cylinder, create_cylinder) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    cr_assert(dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape()) != nullptr);
}

Test(cylinder, cylinder_parameters) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto material = dynamic_cast<Raytracer::plugin::FlatColor *>(so->materials().at(0).get());
    cr_assert(cylinder != nullptr);
    cr_assert_eq(cylinder->pos().data[0][0], 100.0);
    cr_assert_eq(cylinder->pos().data[1][0], 0.0);
    cr_assert_eq(cylinder->pos().data[2][0], 100.0);
    cr_assert_eq(material->color().r(), 255);
    cr_assert_eq(material->color().g(), 64);
    cr_assert_eq(material->color().b(), 255);
    cr_assert_eq(cylinder->radius(), 20.0);
    cr_assert_eq(cylinder->height(), 40.0);
}

Test(cylinder, cylinder_hit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    double t = cylinder->hit(ray);
    cr_assert(t > 0);
}

Test(cylinder, cylinder_hit_near_epsilon_limit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.001}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    double t = cylinder->hit(ray);
    cr_assert(t > 0);
}

Test(cylinder, cylinder_normal) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    auto normal = cylinder->getNormal(ray);
    cr_assert_float_eq(normal.direction.data[0][0], -0.7071067811865475, 0.000001);
    cr_assert_float_eq(normal.direction.data[1][0], 0.0, 0.000001);
    cr_assert_float_eq(normal.direction.data[2][0], -0.7071067811865475, 0.000001);
}