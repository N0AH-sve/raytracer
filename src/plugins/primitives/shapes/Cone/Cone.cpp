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
        auto axis = dir().normalized();
        auto oc = ray.origin.toVec3() - pos();
        constexpr double epsilon = 0.001;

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
            auto t1 = (-b - sqrtD) / (2.0 * a);
            auto t2 = (-b + sqrtD) / (2.0 * a);
            setSideCandidate(t1);
            setSideCandidate(t2);
        }

        if (std::abs(dir_axis) >= epsilon) {
            double baseT = -oc_axis / dir_axis;
            if (baseT > tMin && baseT < closestT) {
                auto local = oc + ray.direction * baseT;
                auto radial = local - axis * local.dot(axis);
                if (radial.lengthSquared() <= _radius * _radius) {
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

        math::Vec3d ref = (std::abs(axis.data[0][0]) < 0.9)
            ? math::makeVec<double, 3>({1.0, 0.0, 0.0})
            : math::makeVec<double, 3>({0.0, 1.0, 0.0});
        auto tangent   = axis.cross(ref).normalized();
        auto bitangent = axis.cross(tangent);

        if (hitBase) {
            auto outwardNormal = -axis;
            rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
            rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
            auto localPerp = (rec.point - pos()) - axis * (rec.point - pos()).dot(axis);
            rec.u = localPerp.dot(tangent)   / _radius * 0.5 + 0.5;
            rec.v = localPerp.dot(bitangent) / _radius * 0.5 + 0.5;
            return true;
        }
        auto local = rec.point - pos();
        auto y = local.dot(axis);
        auto localPerp = local - axis * y;
        auto outwardNormal = (localPerp + axis * (k2 * (_height - y))).normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        rec.u = 0.5 + std::atan2(localPerp.dot(bitangent), localPerp.dot(tangent)) / (2.0 * std::numbers::pi);
        rec.v = y / _height;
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
