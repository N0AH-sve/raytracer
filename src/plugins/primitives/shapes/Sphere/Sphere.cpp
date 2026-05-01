/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include "LibData.hpp"
#include "math/Matrix.hpp"
#include <cmath>

namespace Raytracer::plugin {
    Sphere::Sphere(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            auto it = _setters.find(param.name);
            if (it != _setters.end()) {
                it->second(param);
            }
        }
    }

    bool Sphere::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        math::Vec3d oc = ray.origin.toVec3() - pos();
        auto a = ray.direction.dot(ray.direction);
        auto b = 2.0 * oc.dot(ray.direction);
        auto c = oc.dot(oc) - _radius * _radius;
        auto discriminant = b * b - 4.0 * a * c;

        if (discriminant < 0.0 || a == 0.0)
            return false;

        auto sqrtD = std::sqrt(discriminant);
        auto t = (-b - sqrtD) / (2.0 * a);
        if (t <= tMin || t >= tMax) {
            t = (-b + sqrtD) / (2.0 * a);
            if (t <= tMin || t >= tMax)
                return false;
        }

        rec.t = t;
        rec.point = ray.at(t).toVec3();
        auto outwardNormal = (rec.point - pos()).normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        return true;
    }

    double Sphere::hit(const math::Ray3d &ray) const {
        math::Matrix<double, 3, 1> oc = ray.origin.toVec3() - pos();
        auto a = ray.direction.dot(ray.direction);
        auto b = 2.0 * oc.dot(ray.direction);
        auto c = oc.dot(oc) - _radius * _radius;
        auto discriminant = b * b - 4.0 * a * c;

        if (discriminant < 0.0 || a == 0.0)
            return -1.0;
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

    math::Ray3d Sphere::getNormal(math::Ray3d &ray) const {
        auto t = hit(ray);

        if (t < 0.0)
            throw std::runtime_error("Sphere::getNormal: no hit");
        auto x = ray.direction.data[0][0] * t + ray.origin.data[0][0];
        auto y = ray.direction.data[1][0] * t + ray.origin.data[1][0];
        auto z = ray.direction.data[2][0] * t + ray.origin.data[2][0];

        auto hitPoint = math::makePoint<double, 3>({x, y, z});
        auto normalVec = (hitPoint.toVec3() - pos()).normalized();

        return math::Ray3d(hitPoint, normalVec);
    }
} // namespace Raytracer::plugin