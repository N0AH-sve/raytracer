//
// Created by noah on 04/05/2026.
//

#include "Torus.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

namespace Raytracer::plugin {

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
            double s = 2.0 * std::pow(r, 1.0/3.0);
            return {
                s * std::cos(phi / 3.0) - A / 3.0,
                s * std::cos((phi + 2.0 * M_PI) / 3.0) - A / 3.0,
                s * std::cos((phi + 4.0 * M_PI) / 3.0) - A / 3.0
            };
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
        const std::vector<double> cubicRoots = solveCubic(1.0, 2.0 * p, p * p - 4.0 * r, -q * q);

        if (cubicRoots.empty())
            return {};
        double y = cubicRoots[0];
        std::vector<double> results;
        double sqrt2yp = std::sqrt(std::max(0.0, 2.0 * y + p));
        if (sqrt2yp < 1e-10) {
            auto q1 = solveQuadratic(1.0, 0, y + std::sqrt(std::max(0.0, y * y - r)));
            auto q2 = solveQuadratic(1.0, 0, y - std::sqrt(std::max(0.0, y * y - r)));
            results.insert(results.end(), q1.begin(), q1.end());
            results.insert(results.end(), q2.begin(), q2.end());
        } else {
            auto q1 = solveQuadratic(1.0, sqrt2yp, y + (p + 2.0 * y - q / sqrt2yp) / (2.0 * sqrt2yp)); // Attention ici q est inversé selon la convention
            auto res1 = solveQuadratic(1.0, sqrt2yp, y - q / (2.0 * sqrt2yp));
            auto res2 = solveQuadratic(1.0, -sqrt2yp, y + q / (2.0 * sqrt2yp));
            results.insert(results.end(), res1.begin(), res1.end());
            results.insert(results.end(), res2.begin(), res2.end());
        }
        for (double &root : results) root -= A / 4.0;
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
        double sum_d2 = DX*DX + DY*DY + DZ*DZ;
        double sum_od = OX*DX + OY*DY + OZ*DZ;
        double sum_o2 = OX*OX + OY*OY + OZ*OZ;
        double R2 = _radius * _radius;
        double r2 = _cylinderRadius * _cylinderRadius;
        double k = sum_o2 - R2 - r2;
        double a = sum_d2 * sum_d2;
        double b = 4.0 * sum_d2 * sum_od;
        double c = 2.0 * sum_d2 * k + 4.0 * sum_od * sum_od + 4.0 * R2 * DZ * DZ;
        double d = 4.0 * k * sum_od + 8.0 * R2 * OZ * DZ;
        double e = k * k + 4.0 * R2 * OZ * OZ - 4.0 * R2 * r2;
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
        double paramK = hitX*hitX + hitY*hitY + hitZ*hitZ - (R2 + r2);
        math::Vec3d normalVec;
        normalVec.data[0][0] = 4.0 * hitX * paramK;
        normalVec.data[1][0] = 4.0 * hitY * paramK;
        normalVec.data[2][0] = 4.0 * hitZ * (paramK + 2.0 * R2);
        rec.normal = normalVec.normalized();
        rec.frontFace = ray.direction.dot(rec.normal) < 0;
        if (!rec.frontFace) {
            rec.normal.data[0][0] = -rec.normal.data[0][0];
            rec.normal.data[1][0] = -rec.normal.data[1][0];
            rec.normal.data[2][0] = -rec.normal.data[2][0];
        }
        return true;
    }

} // namespace Raytracer::plugin