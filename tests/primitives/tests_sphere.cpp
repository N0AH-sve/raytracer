/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_sphere
*/

#include <criterion/criterion.h>
#include "FileParsing.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/shapes/Sphere.hpp"
#include "math/Ray.hpp"
#include "math/Matrix.hpp"

Test (sphere, sphere_hit)
{
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(primitives.at(0).get());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    double t = sphere->hit(ray);
    cr_assert(t > 0);
}

Test(sphere, sphere_hit_tangent_limit)
{
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/sphere.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto sphere = dynamic_cast<Raytracer::plugin::Sphere *>(primitives.at(0).get());

    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{-10.0}, {35.0}, {-2.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);

    double t = sphere->hit(ray);
    cr_assert(t > 0);
}