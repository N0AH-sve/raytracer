/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AABB
*/

#include "raytrace/AABB.hpp"

namespace Raytracer {

    bool AABB::hit(const math::Ray3d &ray, double tMin, double tMax) const {
        for (int i = 0; i < 3; ++i) {
            double invD = 1.0 / ray.direction.data[i][0];
            double t0 = (min.data[i][0] - ray.origin.data[i][0]) * invD;
            double t1 = (max.data[i][0] - ray.origin.data[i][0]) * invD;
            if (invD < 0.0)
                std::swap(t0, t1);
            tMin = std::max(t0, tMin);
            tMax = std::min(t1, tMax);
            if (tMax <= tMin)
                return false;
        }
        return true;
    }

    AABB AABB::surrounding(const AABB &a, const AABB &b) {
        AABB result;
        for (int i = 0; i < 3; ++i) {
            result.min.data[i][0] = std::min(a.min.data[i][0], b.min.data[i][0]);
            result.max.data[i][0] = std::max(a.max.data[i][0], b.max.data[i][0]);
        }
        return result;
    }

} // namespace Raytracer
