/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AIntegrator
*/

#pragma once
#include "raytrace/HitRecord.hpp"
#include "raytrace/IAccelerator.hpp"
#include "raytrace/IIntegrator.hpp"
#include <optional>

namespace Raytracer {
    class AIntegrator : public IIntegrator {
    public:
        ~AIntegrator() override = default;

    protected:
        [[nodiscard]] std::optional<HitRecord> intersect(const math::Ray3d &ray,
                                                          const IAccelerator &accel) const;
        [[nodiscard]] double inShadow(const math::Vec3d &point, const math::Vec3d &dir,
                                      double distance, const IAccelerator &accel) const;
    };
} // namespace Raytracer
