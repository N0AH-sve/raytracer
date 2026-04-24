/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include "LibData.hpp"
#include <cmath>

namespace Raytracer::plugin {
    Sphere::Sphere(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "pos") {
                setPos(param);
            } else if (param.name == "r") {
                _radius = std::get<double>(param.value);
            } else if (param.name == "color") {
                setColor(param);
            } else if (param.name == "dir") {
                setDir(param);
            }
        }
    }
    double Sphere::hit(const math::Ray3d &ray) const {
        math::Matrix<double, 3, 1> oc = ray.origin.toVec3() - pos();
        auto a = ray.direction.dot(ray.direction);
        auto b = 2.0 * oc.dot(ray.direction);
        auto c = oc.dot(oc) - _radius * _radius;
        auto discriminant = b * b - 4.0 * a * c;

        if (discriminant < 0.0 || a == 0.0) {
            return -1.0;
        }
        auto sqrt_discriminant = sqrt(discriminant);
        auto t1 = (-b - sqrt_discriminant) / (2.0 * a);
        auto t2 = (-b + sqrt_discriminant) / (2.0 * a);
        if (t1 > 0.001 && t2 > 0.001) {
            return (t1 < t2) ? t1 : t2;
        } else if (t1 > 0.001) {
            return t1;
        } else if (t2 > 0.001) {
            return t2;
        }
        return -1.0;
    }
}