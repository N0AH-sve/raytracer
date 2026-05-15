/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cone
*/

#include "Cone.hpp"
#include "math/Ray.hpp"
#include <cmath>
#include <numbers>

namespace Raytracer::plugin {
    void Cone::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Cone>::bakeTransformation(matrix);
    }

    Cone::Cone(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Cone::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto worldToLocal = this->getInverseTransform();
        math::Ray3d localRay = ray.transformed(worldToLocal);
        auto localAxis = math::makeVec<double, 3>({0, 1, 0});
        auto localPos = math::makeVec<double, 3>({0, 0, 0});
        auto oc = localRay.origin.toVec3() - localPos;
        constexpr double epsilon = 0.001;

        double k2 = (_radius / _height) * (_radius / _height);
        double dir_axis = localRay.direction.dot(localAxis);
        double oc_axis = oc.dot(localAxis);

        auto dir_perp = localRay.direction - localAxis * dir_axis;
        auto oc_perp = oc - localAxis * oc_axis;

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

        double closestT = tMax;
        bool hitSide = false;
        bool hitBase = false;

        if (std::abs(a) < epsilon) {
            if (std::abs(b) >= epsilon) {
                double t = -c / b;
                if (inRange(t)) {
                    closestT = t;
                    hitSide = true;
                }
            }
        } else if (discriminant >= 0.0) {
            double sqrtD = std::sqrt(discriminant);
            double t1 = (-b - sqrtD) / (2.0 * a);
            double t2 = (-b + sqrtD) / (2.0 * a);
            if (inRange(t1) && t1 < closestT) {
                closestT = t1;
                hitSide = true;
            }
            if (inRange(t2) && t2 < closestT) {
                closestT = t2;
                hitSide = true;
            }
        }

        if (std::abs(dir_axis) >= epsilon) {
            double baseT = -oc_axis / dir_axis;
            if (baseT > tMin && baseT < closestT) {
                auto pLocal = oc + localRay.direction * baseT;
                if (pLocal.dot(pLocal) <= _radius * _radius + epsilon) {
                    closestT = baseT;
                    hitSide = false;
                    hitBase = true;
                }
            }
        }

        if (!hitSide && !hitBase)
            return false;

        rec.t = closestT;
        rec.point = ray.at(closestT).toVec3();

        math::Vec3d localNormal;
        auto pHitLocal = localRay.at(closestT).toVec3() - localPos;
        if (hitBase) {
            localNormal = -localAxis;
        } else {
            double y = pHitLocal.dot(localAxis);
            auto pPerp = pHitLocal - localAxis * y;
            localNormal = (pPerp + localAxis * (k2 * (_height - y))).normalized();
        }

        math::Mat4d normalMatrix = worldToLocal.transpose();
        math::Matrix<double, 4, 1> n4;
        n4.at(0, 0) = localNormal.at(0, 0);
        n4.at(1, 0) = localNormal.at(1, 0);
        n4.at(2, 0) = localNormal.at(2, 0);
        n4.at(3, 0) = 0.0;

        math::Vec3d outwardNormal = (normalMatrix * n4).toVec3().normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;

        return true;
    }

    std::optional<AABB> Cone::boundingBox() const {
        math::Vec3d localMin = math::makeVec<double, 3>({-_radius, 0.0, -_radius});
        math::Vec3d localMax = math::makeVec<double, 3>({_radius, _height, _radius});

        auto modelMatrix = this->getTransformation();
        double inf = std::numeric_limits<double>::infinity();
        math::Vec3d worldMin = math::makeVec<double, 3>({inf, inf, inf});
        math::Vec3d worldMax = math::makeVec<double, 3>({-inf, -inf, -inf});

        for (int i = 0; i < 8; ++i) {
            math::Matrix<double, 4, 1> corner4;
            corner4.at(0, 0) = (i & 1) ? localMax.at(0, 0) : localMin.at(0, 0);
            corner4.at(1, 0) = (i & 2) ? localMax.at(1, 0) : localMin.at(1, 0);
            corner4.at(2, 0) = (i & 4) ? localMax.at(2, 0) : localMin.at(2, 0);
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

} // namespace Raytracer::plugin
