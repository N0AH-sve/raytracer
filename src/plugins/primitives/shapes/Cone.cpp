/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cone
*/

#include "Cone.hpp"
#include "math/Ray.hpp"
#include <cmath>

namespace Raytracer::plugin {
    Cone::Cone(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            auto it = _setters.find(param.name);
            if (it != _setters.end()) {
                it->second(param);
            }
        }
    }

    bool Cone::isValidHit(double t, double pos_y, double dir_y) const {
        if (t < 0.001)
            return false;
        double y = pos_y + t * dir_y;
        return y >= 0.0 && y <= _height;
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

        if (std::abs(a) < 0.001) {
            if (std::abs(b) < 0.001) {
                return -1.0;
            }
            double t = -c / b;
            return isValidHit(t, pos_y, dir_y) ? t : -1.0;
        }
        if (discriminant >= 0) {
            auto t1 = (-b - sqrt(discriminant)) / (2 * a);
            auto t2 = (-b + sqrt(discriminant)) / (2 * a);
            if (isValidHit(t1, pos_y, dir_y)) {
                return t1;
            }
            if (isValidHit(t2, pos_y, dir_y)) {
                return t2;
            }
        }
        return -1.0;
    }

    math::Ray3d Cone::getNormal(math::Ray3d &ray) const{
        auto t = hit(ray);

        if (t < 0.0)
            throw std::runtime_error("Cone::getNormal: no hit");
        auto hit_x = ray.direction.data[0][0] * t + ray.origin.data[0][0];
        auto hit_y = ray.direction.data[1][0] * t + ray.origin.data[1][0];
        auto hit_z = ray.direction.data[2][0] * t + ray.origin.data[2][0];
        auto hitPoint = math::makePoint<double, 3>({hit_x, hit_y, hit_z});
        auto local = hitPoint.toVec3() - pos();
        auto x = local.data[0][0];
        auto y = local.data[1][0];
        auto z = local.data[2][0];
        auto k2 = (_radius / _height) * (_radius / _height);
        auto normalVec = math::makeVec<double, 3>({
            x,
            k2 * (_height - y),
            z
        }).normalized();

        return math::Ray3d(hitPoint, normalVec);
    }
} // namespace Raytracer::plugin