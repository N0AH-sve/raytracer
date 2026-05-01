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

    bool Cone::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto axis = dir().normalized();
        auto oc = ray.origin.toVec3() - pos();

        double k2 = (_radius / _height) * (_radius / _height);
        double dir_axis = ray.direction.dot(axis);
        double oc_axis = oc.dot(axis);

        auto dir_perp = ray.direction - axis * dir_axis;
        auto oc_perp = oc - axis * oc_axis;

        double h_minus_y = _height - oc_axis;
        double a = dir_perp.dot(dir_perp) - k2 * dir_axis * dir_axis;
        double b = 2.0 * (oc_perp.dot(dir_perp) + k2 * h_minus_y * dir_axis);
        double c = oc_perp.dot(oc_perp) - k2 * h_minus_y * h_minus_y;
        double discriminant = b * b - 4.0 * a * c;

        auto inRange = [&](double t) {
            if (t <= tMin || t >= tMax)
                return false;
            double y = oc_axis + t * dir_axis;
            return y >= 0.0 && y <= _height;
        };

        double t = -1.0;
        if (std::abs(a) < 0.001) {
            if (std::abs(b) >= 0.001) {
                double candidate = -c / b;
                if (inRange(candidate))
                    t = candidate;
            }
        } else if (discriminant >= 0.0) {
            auto sqrtD = std::sqrt(discriminant);
            auto t1 = (-b - sqrtD) / (2.0 * a);
            auto t2 = (-b + sqrtD) / (2.0 * a);
            if (inRange(t1))
                t = t1;
            else if (inRange(t2))
                t = t2;
        }

        if (t < 0.0)
            return false;

        rec.t = t;
        rec.point = ray.at(t).toVec3();
        auto local = rec.point - pos();
        auto x = local.data[0][0];
        auto y = local.data[1][0];
        auto z = local.data[2][0];
        auto outwardNormal = math::makeVec<double, 3>({x, k2 * (_height - y), z}).normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        return true;
    }

    double Cone::hit(const math::Ray3d &ray) const {
        auto axis = dir().normalized();
        auto oc = ray.origin.toVec3() - pos();

        double k2 = (_radius / _height) * (_radius / _height);
        double dir_axis = ray.direction.dot(axis);
        double oc_axis = oc.dot(axis);

        auto dir_perp = ray.direction - axis * dir_axis;
        auto oc_perp = oc - axis * oc_axis;

        double h_minus_y = _height - oc_axis;
        double a = dir_perp.dot(dir_perp) - k2 * dir_axis * dir_axis;
        double b = 2.0 * (oc_perp.dot(dir_perp) + k2 * h_minus_y * dir_axis);
        double c = oc_perp.dot(oc_perp) - k2 * h_minus_y * h_minus_y;
        double discriminant = b * b - 4.0 * a * c;

        if (std::abs(a) < 0.001) {
            if (std::abs(b) < 0.001) {
                return -1.0;
            }
            double t = -c / b;
            return isValidHit(t, oc_axis, dir_axis) ? t : -1.0;
        }
        if (discriminant >= 0) {
            auto t1 = (-b - sqrt(discriminant)) / (2 * a);
            auto t2 = (-b + sqrt(discriminant)) / (2 * a);
            if (isValidHit(t1, oc_axis, dir_axis)) {
                return t1;
            }
            if (isValidHit(t2, oc_axis, dir_axis)) {
                return t2;
            }
        }
        return -1.0;
    }

    math::Ray3d Cone::getNormal(math::Ray3d &ray) const {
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
        auto normalVec = math::makeVec<double, 3>({x, k2 * (_height - y), z}).normalized();

        return math::Ray3d(hitPoint, normalVec);
    }
} // namespace Raytracer::plugin