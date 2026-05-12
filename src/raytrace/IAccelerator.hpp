/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** IAccelerator
*/

#pragma once
#include "math/Ray.hpp"
#include "raytrace/HitRecord.hpp"
#include <optional>

namespace Raytracer {
    class IAccelerator {
    public:
        virtual ~IAccelerator() = default;
        virtual std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                              double tMax) const = 0;
    };
} // namespace Raytracer
