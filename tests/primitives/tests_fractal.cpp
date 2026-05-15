/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_fractal
*/

#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "parsing/LibData.hpp"
#include "plugins/primitives/shapes/Fractals/Fractal.hpp"
#include "raytrace/HitRecord.hpp"
#include "utils/RawValue.hpp"
#include <criterion/criterion.h>
#include <limits>

namespace {
    using Data = Raytracer::data::LibData::Data<Raytracer::utils::RawValue>;

    Data value(const std::string &name, Raytracer::utils::RawValue rawValue) {
        Data data;
        data.name = name;
        data.value = std::move(rawValue);
        return data;
    }

    Data vec3(const std::string &name, double x, double y, double z) {
        Data data;
        data.name = name;
        data.parameters = {
            value("x", x),
            value("y", y),
            value("z", z),
        };
        return data;
    }

    Data fractalData() {
        Data data;
        data.name = "fractal";
        data.parameters = {
            value("type", std::string("mandelbulb")),
            vec3("pos", 0.0, 0.0, 0.0),
            value("radius", 10.0),
            value("bounds", 2.4),
            value("power", 8.0),
            value("iterations", 12),
            value("bailout", 4.0),
            value("epsilon", 0.02),
            value("normal_epsilon", 0.05),
            value("max_steps", 500),
            value("max_distance", 200.0),
        };
        return data;
    }
}

Test(fractal, bounding_box_uses_radius_and_bounds) {
    auto data = fractalData();
    data.parameters[1] = vec3("pos", 2.0, 3.0, 4.0);
    data.parameters[2] = value("radius", 5.0);
    data.parameters[3] = value("bounds", 2.0);
    Raytracer::plugin::Fractal fractal(data);

    auto box = fractal.boundingBox();

    cr_assert(box.has_value());
    cr_assert_float_eq(box->min.data[0][0], -8.0, 0.000001);
    cr_assert_float_eq(box->min.data[1][0], -7.0, 0.000001);
    cr_assert_float_eq(box->min.data[2][0], -6.0, 0.000001);
    cr_assert_float_eq(box->max.data[0][0], 12.0, 0.000001);
    cr_assert_float_eq(box->max.data[1][0], 13.0, 0.000001);
    cr_assert_float_eq(box->max.data[2][0], 14.0, 0.000001);
}

Test(fractal, ray_from_far_camera_hits_mandelbulb) {
    auto data = fractalData();
    Raytracer::plugin::Fractal fractal(data);
    auto origin = Raytracer::math::makePoint<double, 3>({0.0, -80.0, 0.0});
    auto direction = Raytracer::math::makeVec<double, 3>({0.0, 1.0, 0.0});
    Raytracer::math::Ray3d ray(origin, direction);
    Raytracer::HitRecord rec;

    bool hit = fractal.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert(hit);
    cr_assert(rec.t > 0.001);
    cr_assert(rec.t < 200.0);
    cr_assert(rec.frontFace);
    cr_assert_float_eq(rec.normal.length(), 1.0, 0.000001);
}

Test(fractal, ray_parallel_outside_bounds_misses) {
    auto data = fractalData();
    Raytracer::plugin::Fractal fractal(data);
    auto origin = Raytracer::math::makePoint<double, 3>({50.0, -80.0, 0.0});
    auto direction = Raytracer::math::makeVec<double, 3>({0.0, 1.0, 0.0});
    Raytracer::math::Ray3d ray(origin, direction);
    Raytracer::HitRecord rec;

    bool hit = fractal.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert_not(hit);
}

Test(fractal, max_distance_stops_before_surface) {
    auto data = fractalData();
    data.parameters[9] = value("max_distance", 40.0);
    Raytracer::plugin::Fractal fractal(data);
    auto origin = Raytracer::math::makePoint<double, 3>({0.0, -80.0, 0.0});
    auto direction = Raytracer::math::makeVec<double, 3>({0.0, 1.0, 0.0});
    Raytracer::math::Ray3d ray(origin, direction);
    Raytracer::HitRecord rec;

    bool hit = fractal.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert_not(hit);
}
