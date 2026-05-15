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
            value("power", 8.0),
            value("iterations", 12),
            value("bailout", 4.0),
            value("epsilon", 0.02),
            value("max_steps", 500),
            value("max_distance", 200.0),
            value("scale", 2.0),
        };
        return data;
    }

    void setParam(Data &data, const std::string &name, Data param) {
        for (auto &current : data.parameters) {
            if (current.name == name) {
                current = std::move(param);
                return;
            }
        }
        data.parameters.push_back(std::move(param));
    }
}

Test(fractal, bounding_box_uses_radius) {
    auto data = fractalData();
    data.parameters[1] = vec3("pos", 2.0, 3.0, 4.0);
    data.parameters[2] = value("radius", 5.0);
    Raytracer::plugin::Fractal fractal(data);

    auto box = fractal.boundingBox();

    cr_assert(box.has_value());
    cr_assert_float_eq(box->min.data[0][0], -3.0, 0.000001);
    cr_assert_float_eq(box->min.data[1][0], -2.0, 0.000001);
    cr_assert_float_eq(box->min.data[2][0], -1.0, 0.000001);
    cr_assert_float_eq(box->max.data[0][0], 7.0, 0.000001);
    cr_assert_float_eq(box->max.data[1][0], 8.0, 0.000001);
    cr_assert_float_eq(box->max.data[2][0], 9.0, 0.000001);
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
    setParam(data, "max_distance", value("max_distance", 40.0));
    Raytracer::plugin::Fractal fractal(data);
    auto origin = Raytracer::math::makePoint<double, 3>({0.0, -80.0, 0.0});
    auto direction = Raytracer::math::makeVec<double, 3>({0.0, 1.0, 0.0});
    Raytracer::math::Ray3d ray(origin, direction);
    Raytracer::HitRecord rec;

    bool hit = fractal.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert_not(hit);
}

Test(fractal, ray_from_far_camera_hits_sierpinski_tetrahedron) {
    auto data = fractalData();
    setParam(data, "type", value("type", std::string("sierpinski_tetrahedron")));
    setParam(data, "iterations", value("iterations", 3));
    setParam(data, "epsilon", value("epsilon", 0.08));
    setParam(data, "max_steps", value("max_steps", 160));
    Raytracer::plugin::Fractal fractal(data);
    auto origin = Raytracer::math::makePoint<double, 3>({2.0, -80.0, 2.0});
    auto direction = Raytracer::math::makeVec<double, 3>({0.0, 1.0, 0.0});
    Raytracer::math::Ray3d ray(origin, direction);
    Raytracer::HitRecord rec;

    bool hit = fractal.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert(hit);
    cr_assert(rec.t > 0.001);
    cr_assert(rec.t < 200.0);
    cr_assert_float_eq(rec.normal.length(), 1.0, 0.000001);
}
