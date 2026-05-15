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

        math::Vec3d oc = localRay.origin.toVec3();
        constexpr double epsilon = 0.001;

        double k2 = 1.0;
        double dir_axis = localRay.direction.at(1, 0);
        double oc_axis = oc.at(1, 0);

        double h_minus_y = 1.0 - oc_axis;
        double a = localRay.direction.at(0, 0) * localRay.direction.at(0, 0) +
                   localRay.direction.at(2, 0) * localRay.direction.at(2, 0) - k2 * dir_axis * dir_axis;
        double b = 2.0 * (oc.at(0, 0) * localRay.direction.at(0, 0) + oc.at(2, 0) * localRay.direction.at(2, 0) +
                          k2 * h_minus_y * dir_axis);
        double c = oc.at(0, 0) * oc.at(0, 0) + oc.at(2, 0) * oc.at(2, 0) - k2 * h_minus_y * h_minus_y;
        double discriminant = b * b - 4.0 * a * c;

        auto inRange = [&](double t) {
            if (t <= tMin || t >= tMax)
                return false;
            double y = oc_axis + t * dir_axis;
            return y >= 0.0 && y <= 1.0;
        };

        double closestT = tMax;
        bool hitSide = false;
        bool hitBase = false;

        auto setSideCandidate = [&](double candidate) {
            if (inRange(candidate) && candidate < closestT) {
                closestT = candidate;
                hitSide = true;
                hitBase = false;
            }
        };

        if (std::abs(a) < epsilon) {
            if (std::abs(b) >= epsilon) {
                double candidate = -c / b;
                setSideCandidate(candidate);
            }
        } else if (discriminant >= 0.0) {
            auto sqrtD = std::sqrt(discriminant);
            setSideCandidate((-b - sqrtD) / (2.0 * a));
            setSideCandidate((-b + sqrtD) / (2.0 * a));
        }

        if (std::abs(dir_axis) >= epsilon) {
            double baseT = -oc_axis / dir_axis;
            if (baseT > tMin && baseT < closestT) {
                auto pLocal = oc + localRay.direction * baseT;
                if (pLocal.at(0, 0) * pLocal.at(0, 0) + pLocal.at(2, 0) * pLocal.at(2, 0) <= 1.0) {
                    closestT = baseT;
                    hitSide = false;
                    hitBase = true;
                }
            }
        }

        if (closestT == tMax)
            return false;

        rec.t = closestT;
        rec.point = ray.at(closestT).toVec3();

        math::Vec3d localNormal;
        if (hitBase) {
            localNormal = math::makeVec<double, 3>({0.0, -1.0, 0.0});
        } else {
            math::Vec3d pLocal = oc + localRay.direction * closestT;
            double r = std::sqrt(pLocal.at(0, 0) * pLocal.at(0, 0) + pLocal.at(2, 0) * pLocal.at(2, 0));
            localNormal = math::makeVec<double, 3>({pLocal.at(0, 0), r, pLocal.at(2, 0)}).normalized();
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
        auto base = pos();
        auto apex = pos() + dir().normalized() * _height;
        auto r = math::makeVec<double, 3>({_radius, _radius, _radius});
        math::Vec3d minPt, maxPt;
        for (int i = 0; i < 3; ++i) {
            minPt.data[i][0] = std::min(base.data[i][0] - _radius, apex.data[i][0]);
            maxPt.data[i][0] = std::max(base.data[i][0] + _radius, apex.data[i][0]);
        }
        return AABB{minPt, maxPt};
    }

} // namespace Raytracer::plugin
