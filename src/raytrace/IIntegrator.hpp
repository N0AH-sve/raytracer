/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** IIntegrator
*/

#pragma once
#include "IObject.hpp"
#include "math/Ray.hpp"
#include "raytrace/IAccelerator.hpp"
#include "utils/Color.hpp"
#include <random>
#include <vector>

namespace Raytracer {
    class IIntegrator {
    public:
        using ObjectList = std::vector<IObject *>;
        using LightList = std::vector<IObject *>;

        virtual ~IIntegrator() = default;
        virtual Color integrate(const math::Ray3d &ray, const IAccelerator &accel,
                                const LightList &lights, int depth, std::mt19937 &rng) const = 0;
        virtual void setBackgroundColor(Color) {}
    };
} // namespace Raytracer
