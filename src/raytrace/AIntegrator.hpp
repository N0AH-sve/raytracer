/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AIntegrator
*/

#pragma once
#include "raytrace/HitRecord.hpp"
#include "raytrace/IIntegrator.hpp"
#include <optional>

namespace Raytracer {
    class AIntegrator : public IIntegrator {
    public:
        ~AIntegrator() override = default;

    protected:
        [[nodiscard]] std::optional<HitRecord> intersect(const math::Ray3d &ray,
                                                          const ObjectList &objects) const;
        [[nodiscard]] bool inShadow(const math::Vec3d &point, const math::Vec3d &dir,
                                    double distance, const ObjectList &objects) const;
    };
} // namespace Raytracer
