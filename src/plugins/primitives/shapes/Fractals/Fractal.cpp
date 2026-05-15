/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Fractal
*/

#include "Fractal.hpp"
#include "math/Ray.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <optional>

namespace Raytracer::plugin {
    Fractal::Fractal(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    double Fractal::mandelbulb(const math::Vec3d &point) const {
        math::Vec3d z = point;
        const math::Vec3d c = point;
        double dr = 1.0;
        double r = 0.0;
        constexpr double minRadius = 1e-8;

        for (std::size_t i = 0; i < _maxIter; ++i) {
            r = z.length();
            if (r > _bailout)
                break;

            if (r < minRadius)
                return 0.0;

            double theta = std::acos(std::clamp(z.data[2][0] / r, -1.0, 1.0));
            double phi = std::atan2(z.data[1][0], z.data[0][0]);
            dr = std::pow(r, _power - 1.0) * _power * dr + 1.0;

            double zr = std::pow(r, _power);
            theta *= _power;
            phi *= _power;

            math::Vec3d next;
            next.data[0][0] = zr * std::sin(theta) * std::cos(phi);
            next.data[1][0] = zr * std::sin(theta) * std::sin(phi);
            next.data[2][0] = zr * std::cos(theta);
            z = next + c;
        }

        if (r < minRadius || dr == 0.0)
            return 0.0;
        return 0.5 * std::log(r) * r / dr;
    }

    double Fractal::tetrahedron(const math::Vec3d &point) {
        const double x = point.data[0][0];
        const double y = point.data[1][0];
        const double z = point.data[2][0];
        const double plane = std::max(
            std::max(-x - y - z, x + y - z),
            std::max(-x + y + z, x - y + z));

        return (plane - 1.0) / std::sqrt(3.0);
    }

    double Fractal::sierpinskiRecursive(const math::Vec3d &point, std::size_t depth) const {
        if (depth == 0)
            return tetrahedron(point);

        const std::array<math::Vec3d, 4> vertices = {
            math::makeVec<double, 3>({1.0, 1.0, 1.0}),
            math::makeVec<double, 3>({-1.0, -1.0, 1.0}),
            math::makeVec<double, 3>({-1.0, 1.0, -1.0}),
            math::makeVec<double, 3>({1.0, -1.0, -1.0}),
        };
        const double scale = std::max(_scale, 1.0001);
        double nearest = std::numeric_limits<double>::infinity();

        for (const auto &vertex : vertices) {
            math::Vec3d childPoint = vertex + (point - vertex) * scale;
            nearest = std::min(nearest, sierpinskiRecursive(childPoint, depth - 1) / scale);
        }
        return nearest;
    }

    double Fractal::sierpinski(const math::Vec3d &point) const {
        return sierpinskiRecursive(point, _maxIter);
    }

    double Fractal::distanceEstimator(const math::Vec3d &point) const {
        math::Vec3d localPoint = (point - pos()) / _radius;

        if (_fractalType == "mandelbulb")
            return mandelbulb(localPoint) * _radius;
        if (_fractalType == "sierpinski")
            return sierpinski(localPoint) * _radius;
        return std::numeric_limits<double>::infinity();
    }

    bool Fractal::intersectBounds(const math::Ray3d &ray, double tMin, double tMax,
                                  double &entry, double &exit) const {
        auto box = boundingBox();

        if (!box)
            return false;
        entry = tMin;
        exit = tMax;
        for (int axis = 0; axis < 3; axis++) {
            double origin = ray.origin.data[axis][0];
            double direction = ray.direction.data[axis][0];
            if (std::abs(direction) < 1e-8) {
                if (origin < box->min.data[axis][0] || origin > box->max.data[axis][0])
                    return false;
                continue;
            }

            double invD = 1.0 / direction;
            double t0 = (box->min.data[axis][0] - origin) * invD;
            double t1 = (box->max.data[axis][0] - origin) * invD;
            if (invD < 0.0)
                std::swap(t0, t1);
            entry = std::max(entry, t0);
            exit = std::min(exit, t1);
            if (exit <= entry)
                return false;
        }
        return true;
    }

    math::Vec3d Fractal::estimateNormal(const math::Vec3d &point) const {
        const double eps = _epsilon * 4.0;
        const math::Vec3d ex = math::makeVec<double, 3>({eps, 0.0, 0.0});
        const math::Vec3d ey = math::makeVec<double, 3>({0.0, eps, 0.0});
        const math::Vec3d ez = math::makeVec<double, 3>({0.0, 0.0, eps});
        math::Vec3d normal;

        normal.data[0][0] = distanceEstimator(point + ex) - distanceEstimator(point - ex);
        normal.data[1][0] = distanceEstimator(point + ey) - distanceEstimator(point - ey);
        normal.data[2][0] = distanceEstimator(point + ez) - distanceEstimator(point - ez);
        if (normal.lengthSquared() < 1e-8)
            return math::makeVec<double, 3>({0.0, 1.0, 0.0});
        return normal.normalized();
    }

    bool Fractal::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        double boundsEntry = tMin;
        double boundsExit = tMax;

        if (!intersectBounds(ray, tMin, tMax, boundsEntry, boundsExit))
            return false;
        const double maxT = std::min({tMax, boundsExit, _maxDistance});
        double t = boundsEntry;

        for (std::size_t i = 0; i < _maxSteps; ++i) {
            math::Vec3d point = ray.at(t).toVec3();
            double distance = distanceEstimator(point);

            if (!std::isfinite(distance) || t > maxT)
                return false;
            if (distance < _epsilon) {
                math::Vec3d outwardNormal = estimateNormal(point);

                rec.t = t;
                rec.point = point;
                rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
                rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
                rec.u = 0.0;
                rec.v = 0.0;
                return true;
            }
            t += std::max(distance, _epsilon);
        }
        return false;
    }

    std::optional<AABB> Fractal::boundingBox() const {
        const double extent = _radius;
        math::Vec3d minPt = pos() - math::Vec3d({extent, extent, extent});
        math::Vec3d maxPt = pos() + math::Vec3d({extent, extent, extent});
        return AABB{minPt, maxPt};
    }

    void Fractal::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Fractal>::bakeTransformation(matrix);
    }

} // namespace Raytracer::plugin
