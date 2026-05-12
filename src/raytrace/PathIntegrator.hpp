/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** PathIntegrator
*/

#pragma once
#include "raytrace/AIntegrator.hpp"

namespace Raytracer {
    class PathIntegrator : public AIntegrator {
    public:
        void setBackgroundColor(Color c) override { _backgroundColor = c; }
        Color integrate(const math::Ray3d &ray, const IAccelerator &accel, const LightList &lights,
                        int depth, std::mt19937 &rng) const override;

    private:
        Color traceRay(const math::Ray3d &ray, const IAccelerator &accel, int depth,
                       std::mt19937 &rng) const;
        Color _backgroundColor{255, 255, 255};
    };
} // namespace Raytracer
