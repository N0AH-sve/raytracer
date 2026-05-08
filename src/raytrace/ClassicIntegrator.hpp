/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ClassicIntegrator
*/

#pragma once
#include "raytrace/AIntegrator.hpp"

namespace Raytracer {
    class ClassicIntegrator : public AIntegrator {
    public:
        Color integrate(const math::Ray3d &ray, const ObjectList &objects, const LightList &lights,
                        int depth, std::mt19937 &rng) const override;

    private:
        Color evalPhong(const math::Vec3d &point, const math::Vec3d &normal, const Color &matColor,
                        const math::Vec3d &viewDir, double shininess, const ObjectList &objects,
                        const LightList &lights) const;
        Color shadeClassicRay(const math::Ray3d &ray, const ObjectList &objects,
                               const LightList &lights, int depth) const;
    };
} // namespace Raytracer
