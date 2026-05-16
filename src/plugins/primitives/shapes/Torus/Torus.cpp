//
// Created by noah on 04/05/2026.
//

#include "Torus.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

namespace Raytracer::plugin {
    void Torus::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Torus>::bakeTransformation(matrix);
    }

    std::vector<double> Torus::solveQuadratic(double a, double b, double c) const {
        double disc = b * b - 4.0 * a * c;
        if (disc < 0)
            return {};
        if (disc == 0)
            return {-b / (2.0 * a)};
        double sqrtD = std::sqrt(disc);
        return {(-b - sqrtD) / (2.0 * a), (-b + sqrtD) / (2.0 * a)};
    }

    std::vector<double> Torus::solveCubic(double a, double b, double c, double d) const {
        if (std::abs(a) < 1e-10)
            return solveQuadratic(b, c, d);
        double A = b / a;
        double B = c / a;
        double C = d / a;
        double p = B - (A * A) / 3.0;
        double q = (2.0 * A * A * A) / 27.0 - (A * B) / 3.0 + C;
        double disc = (q * q) / 4.0 + (p * p * p) / 27.0;
        if (disc > 0) {
            double sqrtD = std::sqrt(disc);
            return {std::cbrt(-q / 2.0 + sqrtD) + std::cbrt(-q / 2.0 - sqrtD) - A / 3.0};
        } else if (disc == 0) {
            double u = std::cbrt(-q / 2.0);
            return {2.0 * u - A / 3.0, -u - A / 3.0};
        } else {
            double r = std::sqrt(-(p * p * p) / 27.0);
            double phi = std::acos(-q / (2.0 * r));
            double s = 2.0 * std::pow(r, 1.0 / 3.0);
            return {s * std::cos(phi / 3.0) - A / 3.0,
                    s * std::cos((phi + 2.0 * std::numbers::pi) / 3.0) - A / 3.0,
                    s * std::cos((phi + 4.0 * std::numbers::pi) / 3.0) - A / 3.0};
        }
    }

    std::vector<double> Torus::solveQuartic(double a, double b, double c, double d, double e) const {
        if (std::abs(a) < 1e-10)
            return solveCubic(b, c, d, e);
        double A = b / a;
        double B = c / a;
        double C = d / a;
        double D = e / a;
        double p = B - (3.0 * A * A) / 8.0;
        double q = (A * A * A) / 8.0 - (A * B) / 2.0 + C;
        double r = (-3.0 * A * A * A * A) / 256.0 + (A * A * B) / 16.0 - (A * C) / 4.0 + D;
        std::vector<double> results;
        if (std::abs(q) < 1e-8) {
            for (double root : solveQuadratic(1.0, p, r)) {
                if (root >= 0.0) {
                    results.push_back(std::sqrt(root));
                    results.push_back(-std::sqrt(root));
                }
            }
        } else {
            auto cubicRoots = solveCubic(1.0, 2.0 * p, p * p - 4.0 * r, -q * q);
            double n = 0.0;
            for (double root : cubicRoots)
                if (root > n)
                    n = root;
            double m = std::sqrt(n);
            if (m < 1e-10)
                return {};
            double halfSum = (n + p) / 2.0, halfDiff = q / (2.0 * m);
            for (double t : solveQuadratic(1.0, m, halfSum - halfDiff))
                results.push_back(t);
            for (double t : solveQuadratic(1.0, -m, halfSum + halfDiff))
                results.push_back(t);
        }
        for (double &root : results)
            root -= A / 4.0;
        return results;
    }

    Torus::Torus(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Torus::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto worldToLocal = this->getInverseTransform();
        math::Ray3d localRay = ray.transformed(worldToLocal);

        double OX = localRay.origin.at(0, 0);
        double OY = localRay.origin.at(1, 0);
        double OZ = localRay.origin.at(2, 0);
        double DX = localRay.direction.at(0, 0);
        double DY = localRay.direction.at(1, 0);
        double DZ = localRay.direction.at(2, 0);

        double sum_d2 = DX * DX + DY * DY + DZ * DZ;
        double sum_od = OX * DX + OY * DY + OZ * DZ;
        double sum_o2 = OX * OX + OY * OY + OZ * OZ;
        double R2 = _radius * _radius;
        double r2 = _cylinderRadius * _cylinderRadius;
        double k = sum_o2 - R2 - r2;

        double a = sum_d2 * sum_d2;
        double b = 4.0 * sum_d2 * sum_od;
        double c = 2.0 * sum_d2 * k + 4.0 * sum_od * sum_od + 4.0 * R2 * DY * DY;
        double d = 4.0 * k * sum_od + 8.0 * R2 * OY * DY;
        double e = k * k + 4.0 * R2 * OY * OY - 4.0 * R2 * r2;

        std::vector<double> roots = solveQuartic(a, b, c, d, e);
        double nearestT = tMax;
        bool hitAnything = false;
        for (double t : roots) {
            if (t > tMin && t < nearestT) {
                nearestT = t;
                hitAnything = true;
            }
        }
        if (!hitAnything)
            return false;

        rec.t = nearestT;
        rec.point = ray.at(nearestT).toVec3();

        math::Vec3d localHit = localRay.at(nearestT).toVec3();
        double hX = localHit.at(0, 0), hY = localHit.at(1, 0), hZ = localHit.at(2, 0);
        double paramK = hX * hX + hY * hY + hZ * hZ - (R2 + r2);

        math::Vec3d localNormal;
        localNormal.at(0, 0) = 4.0 * hX * paramK;
        localNormal.at(1, 0) = 4.0 * hY * (paramK + 2.0 * R2);
        localNormal.at(2, 0) = 4.0 * hZ * paramK;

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

    std::optional<AABB> Torus::boundingBox() const {
        double outer = _radius + _cylinderRadius;
        math::Vec3d localMin = math::makeVec<double, 3>({-outer, -_cylinderRadius, -outer});
        math::Vec3d localMax = math::makeVec<double, 3>({outer, _cylinderRadius, outer});
        auto modelMatrix = this->getTransformation();
        double inf = std::numeric_limits<double>::infinity();
        math::Vec3d worldMin = math::makeVec<double, 3>({inf, inf, inf}),
                    worldMax = math::makeVec<double, 3>({-inf, -inf, -inf});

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