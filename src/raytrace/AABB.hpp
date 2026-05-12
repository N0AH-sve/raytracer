/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AABB — fully inline so plugins can use it without linking against the main binary
*/

#pragma once
#include "math/Ray.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace Raytracer {
    struct AABB {
        math::Vec3d min{};
        math::Vec3d max{};

        AABB() {
            constexpr double inf = std::numeric_limits<double>::infinity();
            for (int i = 0; i < 3; ++i) {
                min.data[i][0] = inf;
                max.data[i][0] = -inf;
            }
        }

        AABB(const math::Vec3d &mn, const math::Vec3d &mx) : min(mn), max(mx) {}

        bool hit(const math::Ray3d &ray, double tMin, double tMax) const {
            constexpr double eps = 1e-8;
            for (int i = 0; i < 3; ++i) {
                double dir = ray.direction.data[i][0];
                double origin = ray.origin.data[i][0];
                if (std::abs(dir) < eps) {
                    if (origin < min.data[i][0] || origin > max.data[i][0])
                        return false;
                    continue;
                }
                double invD = 1.0 / dir;
                double t0 = (min.data[i][0] - origin) * invD;
                double t1 = (max.data[i][0] - origin) * invD;
                if (invD < 0.0)
                    std::swap(t0, t1);
                tMin = std::max(t0, tMin);
                tMax = std::min(t1, tMax);
                if (tMax <= tMin)
                    return false;
            }
            return true;
        }

        static AABB surrounding(const AABB &a, const AABB &b) {
            AABB result;
            for (int i = 0; i < 3; ++i) {
                result.min.data[i][0] = std::min(a.min.data[i][0], b.min.data[i][0]);
                result.max.data[i][0] = std::max(a.max.data[i][0], b.max.data[i][0]);
            }
            return result;
        }

        math::Vec3d centroid() const { return (min + max) * 0.5; }

        int longestAxis() const {
            double dx = max.data[0][0] - min.data[0][0];
            double dy = max.data[1][0] - min.data[1][0];
            double dz = max.data[2][0] - min.data[2][0];
            if (dx >= dy && dx >= dz)
                return 0;
            if (dy >= dz)
                return 1;
            return 2;
        }
    };
} // namespace Raytracer
