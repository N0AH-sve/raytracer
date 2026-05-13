//
// Created by noah on 04/05/2026.
//

#include "Torus.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
#include <numbers>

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
            double u = std::cbrt(-q / 2.0 + sqrtD);
            double v = std::cbrt(-q / 2.0 - sqrtD);
            return {u + v - A / 3.0};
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
        // t^4 + pt^2 + qt + r = 0  (via t = x - A/4)
        double p = B - (3.0 * A * A) / 8.0;
        double q = (A * A * A) / 8.0 - (A * B) / 2.0 + C;
        double r = (-3.0 * A * A * A * A) / 256.0 + (A * A * B) / 16.0 - (A * C) / 4.0 + D;

        std::vector<double> results;

        if (std::abs(q) < 1e-8) {
            for (double root : solveQuadratic(1.0, p, r)) {
                if (root >= 0.0) {
                    double sq = std::sqrt(root);
                    results.push_back(sq);
                    results.push_back(-sq);
                }
            }
        } else {
            // n^3 + 2p*n^2 + (p^2-4r)*n - q^2 = 0
            // n = m^2 où (t^2 + mt + alpha)(t^2 - mt + beta) = tes deux quadratiques à résoudre
            auto cubicRoots = solveCubic(1.0, 2.0 * p, p * p - 4.0 * r, -q * q);
            // Choisit la plus grande racine réelle positive
            double n = 0.0;
            for (double root : cubicRoots)
                if (root > n)
                    n = root;
            double m = std::sqrt(n);
            if (m < 1e-10)
                return {};
            double halfSum = (n + p) / 2.0;
            double halfDiff = q / (2.0 * m);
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
        auto OX = ray.origin.data[0][0] - pos().data[0][0];
        auto OY = ray.origin.data[1][0] - pos().data[1][0];
        auto OZ = ray.origin.data[2][0] - pos().data[2][0];
        auto DX = ray.direction.data[0][0];
        auto DY = ray.direction.data[1][0];
        auto DZ = ray.direction.data[2][0];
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
        auto impactPoint = ray.at(rec.t);
        rec.point.data[0][0] = impactPoint.data[0][0];
        rec.point.data[1][0] = impactPoint.data[1][0];
        rec.point.data[2][0] = impactPoint.data[2][0];
        double hitX = rec.point.data[0][0] - pos().data[0][0];
        double hitY = rec.point.data[1][0] - pos().data[1][0];
        double hitZ = rec.point.data[2][0] - pos().data[2][0];
        double paramK = hitX * hitX + hitY * hitY + hitZ * hitZ - (R2 + r2);
        math::Vec3d normalVec;
        normalVec.data[0][0] = 4.0 * hitX * paramK;
        normalVec.data[1][0] = 4.0 * hitY * (paramK + 2.0 * R2);
        normalVec.data[2][0] = 4.0 * hitZ * paramK;
        auto outwardNormal = normalVec.normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        double phi   = std::atan2(hitZ, hitX);
        double radial = std::sqrt(hitX * hitX + hitZ * hitZ);
        double theta = std::atan2(hitY, radial - _radius);
        rec.u = phi   / (2.0 * std::numbers::pi) + 0.5;
        rec.v = theta / (2.0 * std::numbers::pi) + 0.5;
        return true;
    }

    std::optional<AABB> Torus::boundingBox() const {
        double outer = _radius + _cylinderRadius;
        auto ext = math::makeVec<double, 3>({outer, _cylinderRadius, outer});
        return AABB{pos() - ext, pos() + ext};
    }

} // namespace Raytracer::plugin