/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** LinearAccelerator
*/

#pragma once
#include "raytrace/IAccelerator.hpp"
#include <vector>

namespace Raytracer::plugin {
    class SceneObject;
}

namespace Raytracer {
    class LinearAccelerator : public IAccelerator {
    public:
        LinearAccelerator() = default;
        explicit LinearAccelerator(std::vector<plugin::SceneObject *> objects);

        std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                     double tMax) const override;

    private:
        std::vector<plugin::SceneObject *> _objects;
    };
} // namespace Raytracer
