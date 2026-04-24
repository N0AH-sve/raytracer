/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cone
*/

#include "Cone.hpp"
#include <cmath>

namespace Raytracer::plugin {
    Cone::Cone(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "pos") {
                setPos(param);
            } else if (param.name == "r") {
                _radius = std::get<double>(param.value);
            } else if (param.name == "h" && std::get<double>(param.value) > 0.0) {
                _height = std::get<double>(param.value);
            } else if (param.name == "color") {
                setColor(param);
            } else if (param.name == "dir") {
                setDir(param);
            }
        }
    }

    double Cone::hit(const math::Ray3d &ray) const {
        auto oc = ray.origin.toVec3() - pos();
        auto dir_x = ray.direction.data[0][0];
        auto dir_y = ray.direction.data[1][0];
        auto dir_z = ray.direction.data[2][0];
        auto pos_x = oc.data[0][0];
        auto pos_y = oc.data[1][0];
        auto pos_z = oc.data[2][0];
        auto k2 = (_radius / _height) * (_radius / _height);

        auto a = dir_x * dir_x + dir_z * dir_z - k2 * dir_y * dir_y;
        auto b = 2.0 * (pos_x * dir_x + pos_z * dir_z + k2 * (_height - pos_y) * dir_y);
        auto c = pos_x * pos_x + pos_z * pos_z - k2 * (_height - pos_y) * (_height - pos_y);
        auto discriminant = b * b - 4 * a * c;

        auto arr = 0.001;
        if (std::abs(a) < arr) {
            if (std::abs(b) < arr) {
                return -1.0;
            }
            double t = -c / b;
            return t > arr ? t : -1.0;
        }
        if (discriminant >= 0) {
            auto t1 = (-b - sqrt(discriminant)) / (2 * a);
            auto t2 = (-b + sqrt(discriminant)) / (2 * a);
            if (t1 > arr) {
                return t1;
            }
            if (t2 > arr) {
                return t2;
            }
        }
        return -1.0;
    }
}