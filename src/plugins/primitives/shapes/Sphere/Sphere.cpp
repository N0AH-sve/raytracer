/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "parsing/LibData.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace Raytracer::plugin {
    Sphere::Sphere(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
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
        rec.u = 0.5 + std::atan2(outwardNormal.data[2][0], outwardNormal.data[0][0]) / (2.0 * std::numbers::pi);
        rec.v = 0.5 - std::asin(std::clamp(outwardNormal.data[1][0], -1.0, 1.0)) / std::numbers::pi;
        return true;
    }

    std::optional<AABB> Sphere::boundingBox() const {
        auto r = math::makeVec<double, 3>({_radius, _radius, _radius});
        return AABB{pos() - r, pos() + r};
    }

    void Sphere::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Sphere>::bakeTransformation(matrix);

        double scaleX = std::sqrt(matrix.at(0, 0) * matrix.at(0, 0) + matrix.at(1, 0) * matrix.at(1, 0) +
                                  matrix.at(2, 0) * matrix.at(2, 0));
        _radius *= scaleX;
    }

} // namespace Raytracer::plugin