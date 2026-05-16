#include "Cylinder.hpp"
#include "math/Ray.hpp"
#include <cmath>
#include <limits>
#include <numbers>

namespace Raytracer::plugin {
    void Cylinder::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Cylinder>::bakeTransformation(matrix);
    }

    Cylinder::Cylinder(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Cylinder::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto worldToLocal = this->getInverseTransform();
        math::Ray3d localRay = ray.transformed(worldToLocal);

        math::Vec3d oc = localRay.origin.toVec3();
        auto dir_x = localRay.direction.at(0, 0);
        auto dir_y = localRay.direction.at(1, 0);
        auto dir_z = localRay.direction.at(2, 0);
        auto pos_x = oc.at(0, 0);
        auto pos_y = oc.at(1, 0);
        auto pos_z = oc.at(2, 0);
        constexpr double epsilon = 0.001;

        auto a = dir_x * dir_x + dir_z * dir_z;
        auto b = 2.0 * (pos_x * dir_x + pos_z * dir_z);
        auto c = pos_x * pos_x + pos_z * pos_z - (_radius * _radius);
        auto discriminant = b * b - 4.0 * a * c;

        auto inRange = [&](double t) {
            if (t <= tMin || t >= tMax)
                return false;
            double y = pos_y + t * dir_y;
            return y >= 0.0 && y <= _height;
        };

        double closestT = tMax;
        math::Vec3d localNormal;
        bool hitAny = false;

        auto setSideCandidate = [&](double candidate) {
            if (inRange(candidate) && candidate < closestT) {
                closestT = candidate;
                auto pLocal = oc + localRay.direction * candidate;
                localNormal = math::makeVec<double, 3>({pLocal.at(0, 0), 0.0, pLocal.at(2, 0)}).normalized();
                hitAny = true;
            }
        };

        if (std::abs(a) > epsilon) {
            if (discriminant >= 0) {
                double sqrtD = std::sqrt(discriminant);
                setSideCandidate((-b - sqrtD) / (2.0 * a));
                setSideCandidate((-b + sqrtD) / (2.0 * a));
            }
        }

        if (std::abs(dir_y) > epsilon) {
            double t0 = (0.0 - pos_y) / dir_y;
            if (t0 > tMin && t0 < closestT) {
                auto p = oc + localRay.direction * t0;
                if (p.at(0, 0) * p.at(0, 0) + p.at(2, 0) * p.at(2, 0) <= (_radius * _radius) + epsilon) {
                    closestT = t0;
                    localNormal = math::makeVec<double, 3>({0.0, -1.0, 0.0});
                    hitAny = true;
                }
            }
            double t1 = (_height - pos_y) / dir_y;
            if (t1 > tMin && t1 < closestT) {
                auto p = oc + localRay.direction * t1;
                if (p.at(0, 0) * p.at(0, 0) + p.at(2, 0) * p.at(2, 0) <= (_radius * _radius) + epsilon) {
                    closestT = t1;
                    localNormal = math::makeVec<double, 3>({0.0, 1.0, 0.0});
                    hitAny = true;
                }
            }
        }

        if (!hitAny)
            return false;

        rec.t = closestT;
        rec.point = ray.at(closestT).toVec3();

        math::Mat4d normalMatrix = worldToLocal.transpose();
        math::Matrix<double, 4, 1> n4;
        n4.at(0, 0) = localNormal.at(0, 0);
        n4.at(1, 0) = localNormal.at(1, 0);
        n4.at(2, 0) = localNormal.at(2, 0);
        n4.at(3, 0) = 0.0;

        math::Vec3d worldNormal = (normalMatrix * n4).toVec3().normalized();
        rec.frontFace = ray.direction.dot(worldNormal) < 0.0;
        rec.normal = rec.frontFace ? worldNormal : -worldNormal;

        return true;
    }

    std::optional<AABB> Cylinder::boundingBox() const {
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