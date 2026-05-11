/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_sphere
*/

#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "parsing/FileParsing.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/shapes/Sphere/Sphere.hpp"
#include "raytrace/HitRecord.hpp"
#include <criterion/criterion.h>
#include <limits>

Test(sphere, sphere_hit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = sphere->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(sphere, sphere_hit_tangent_limit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());

    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{-10.0}, {35.0}, {-2.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = sphere->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(sphere, sphere_hit_near_epsilon_limit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());

    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = sphere->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(sphere, sphere_get_normal) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(so->shape());

    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    sphere->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    // Outward normal always points from center to hit point
    auto outward = rec.frontFace ? rec.normal : -rec.normal;
    auto expected = (rec.point - sphere->pos()).normalized();
    cr_assert_float_eq(outward.data[0][0], expected.data[0][0], 0.00001);
    cr_assert_float_eq(outward.data[1][0], expected.data[1][0], 0.00001);
    cr_assert_float_eq(outward.data[2][0], expected.data[2][0], 0.00001);
}