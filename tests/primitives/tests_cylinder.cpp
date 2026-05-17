/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_cylinder
*/

#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "parsing/FileParsing.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/flat_color/FlatColor.hpp"
#include "plugins/primitives/shapes/Cylinder/Cylinder.hpp"
#include "raytrace/HitRecord.hpp"
#include <criterion/criterion.h>
#include <limits>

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
    auto material = dynamic_cast<const Raytracer::plugin::FlatColor *>(so->material());
    cr_assert(cylinder != nullptr);
    cr_assert_eq(cylinder->pos().data[0][0], 100.0);
    cr_assert_eq(cylinder->pos().data[1][0], 0.0);
    cr_assert_eq(cylinder->pos().data[2][0], 100.0);
    cr_assert_float_eq(cylinder->getInverseTransform().data[0][3], -100.0, 0.000001);
    cr_assert_float_eq(cylinder->getInverseTransform().data[1][3], 0.0, 0.000001);
    cr_assert_float_eq(cylinder->getInverseTransform().data[2][3], -100.0, 0.000001);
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
    auto Point = Raytracer::math::makePoint<double, 3>({0.0, 0.0, 0.0});
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cylinder->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(cylinder, cylinder_hit_near_epsilon_limit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::makePoint<double, 3>({0.0, 0.0, 0.0});
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.001}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cylinder->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(cylinder, cylinder_hit_bottom_cap) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::makePoint<double, 3>({100.0, -30.0, 100.0});
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{0.0}, {1.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cylinder->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert(hit);
    cr_assert_float_eq(rec.t, 30.0, 0.000001);
    cr_assert(rec.frontFace);
    cr_assert_float_eq(rec.normal.data[0][0], 0.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[1][0], -1.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[2][0], 0.0, 0.000001);
}

Test(cylinder, cylinder_hit_top_cap) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::makePoint<double, 3>({100.0, 70.0, 100.0});
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{0.0}, {-1.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cylinder->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert(hit);
    cr_assert_float_eq(rec.t, 30.0, 0.000001);
    cr_assert(rec.frontFace);
    cr_assert_float_eq(rec.normal.data[0][0], 0.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[1][0], 1.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[2][0], 0.0, 0.000001);
}

Test(cylinder, cylinder_normal) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cylinder.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cylinder = dynamic_cast<Raytracer::plugin::Cylinder *>(so->shape());
    auto Point = Raytracer::math::makePoint<double, 3>({0.0, 0.0, 0.0});
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {100.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    cylinder->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert_float_eq(rec.normal.data[0][0], -0.7071067811865475, 0.000001);
    cr_assert_float_eq(rec.normal.data[1][0], 0.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[2][0], -0.7071067811865475, 0.000001);
}
