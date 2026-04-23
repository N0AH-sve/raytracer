/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include "LibData.hpp"

namespace Raytracer::plugin {
    Sphere::Sphere(data::LibData &_libData) {
        auto data = _libData.data();
        for (const auto &param : data.parameters) {
            if (param.name == "pos") {
                setPos(param);
            } else if (param.name == "r") {
                _radius = std::get<double>(param.value);
            } else if (param.name == "color") {
                setColor(param);
            }
        }
    }

    double Sphere::hit(const math::Ray3d &ray) const { // a fix later
        math::Matrix<double, 3, 1> oc = ray.origin.toVec3() - math::Matrix<double, 3, 1>{};
        double a = ray.direction.dot(ray.direction);
        double b = 2.0 * oc.dot(ray.direction);
        double c = oc.dot(oc) - _radius * _radius;
        double discriminant = b * b - 4 * a * c;

        if (discriminant < 0) {
            return -1.0;
        } else {
            return (-b - sqrt(discriminant)) / (2.0 * a);
        }
    }
}