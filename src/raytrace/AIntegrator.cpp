/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AIntegrator
*/

#include "raytrace/AIntegrator.hpp"
#include <cmath>
#include <limits>

namespace Raytracer {

    std::optional<HitRecord> AIntegrator::intersect(const math::Ray3d &ray,
                                                     const IAccelerator &accel) const {
        return accel.hit(ray, 0.001, std::numeric_limits<double>::infinity());
    }

    bool AIntegrator::inShadow(const math::Vec3d &point, const math::Vec3d &dir, double distance,
                                const IAccelerator &accel) const {
        auto orig = math::makePoint<double, 3>({point.data[0][0], point.data[1][0], point.data[2][0]});
        math::Ray3d shadowRay(orig, dir);
        return accel.hit(shadowRay, 0.001, distance - 0.001).has_value();
    }

} // namespace Raytracer
