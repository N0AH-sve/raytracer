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
        auto worldToLocal = this->getInverseTransform();
        math::Ray3d localRay = ray.transformed(worldToLocal);

        const auto center = pos();
        const auto centerPoint = math::makePoint<double, 3>({
            center.at(0, 0),
            center.at(1, 0),
            center.at(2, 0),
        });
        math::Vec3d localPos = math::transformPoint<double, 3>(worldToLocal, centerPoint).toVec3();
        math::Vec3d oc = localRay.origin.toVec3() - localPos;

        auto a = localRay.direction.dot(localRay.direction);
        auto b = 2.0 * oc.dot(localRay.direction);
        auto c = oc.dot(oc) - (_radius * _radius);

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

        math::Vec3d localHit = localRay.at(t).toVec3() - localPos;
        math::Vec3d localNormal = localHit / _radius;

        math::Mat4d normalMatrix = worldToLocal.transpose();
        math::Matrix<double, 4, 1> n4;
        n4.at(0, 0) = localNormal.at(0, 0);
        n4.at(1, 0) = localNormal.at(1, 0);
        n4.at(2, 0) = localNormal.at(2, 0);
        n4.at(3, 0) = 0.0;

        math::Vec3d outwardNormal = (normalMatrix * n4).toVec3().normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;

        rec.u = 0.5 + std::atan2(localNormal.at(2, 0), localNormal.at(0, 0)) / (2.0 * std::numbers::pi);
        rec.v = 0.5 - std::asin(std::clamp(localNormal.at(1, 0), -1.0, 1.0)) / std::numbers::pi;

        return true;
    }

    std::optional<AABB> Sphere::boundingBox() const {
        auto modelMatrix = this->getTransformation();
        auto worldToLocal = this->getInverseTransform();
        const auto center = pos();
        const auto centerPoint = math::makePoint<double, 3>({
            center.at(0, 0),
            center.at(1, 0),
            center.at(2, 0),
        });
        math::Vec3d localPos = math::transformPoint<double, 3>(worldToLocal, centerPoint).toVec3();
        math::Vec3d minLocal = localPos - math::makeVec<double, 3>({_radius, _radius, _radius});
        math::Vec3d maxLocal = localPos + math::makeVec<double, 3>({_radius, _radius, _radius});

        double inf = std::numeric_limits<double>::infinity();
        math::Vec3d worldMin = math::makeVec<double, 3>({inf, inf, inf});
        math::Vec3d worldMax = math::makeVec<double, 3>({-inf, -inf, -inf});

        for (int i = 0; i < 8; ++i) {
            math::Matrix<double, 4, 1> corner4;
            corner4.at(0, 0) = (i & 1) ? maxLocal.at(0, 0) : minLocal.at(0, 0);
            corner4.at(1, 0) = (i & 2) ? maxLocal.at(1, 0) : minLocal.at(1, 0);
            corner4.at(2, 0) = (i & 4) ? maxLocal.at(2, 0) : minLocal.at(2, 0);
            corner4.at(3, 0) = 1.0;

            math::Vec3d worldCorner = (modelMatrix * corner4).toVec3();

            for (int j = 0; j < 3; ++j) {
                if (worldCorner.at(j, 0) < worldMin.at(j, 0))
                    worldMin.at(j, 0) = worldCorner.at(j, 0);
                if (worldCorner.at(j, 0) > worldMax.at(j, 0))
                    worldMax.at(j, 0) = worldCorner.at(j, 0);
            }
        }
        return AABB{worldMin, worldMax};
    }

    void Sphere::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Sphere>::bakeTransformation(matrix);

        double scaleX = std::sqrt(matrix.at(0, 0) * matrix.at(0, 0) + matrix.at(1, 0) * matrix.at(1, 0) +
                                  matrix.at(2, 0) * matrix.at(2, 0));
        _radius *= scaleX;
    }

} // namespace Raytracer::plugin
