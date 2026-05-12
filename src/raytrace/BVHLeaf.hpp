/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHLeaf
*/

#pragma once
#include "raytrace/AABB.hpp"
#include "raytrace/IAccelerator.hpp"

namespace Raytracer::plugin {
    class SceneObject;
}

namespace Raytracer {
    class BVHLeaf : public IAccelerator {
    public:
        BVHLeaf(plugin::SceneObject *object, const AABB &box);

        std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                     double tMax) const override;

    private:
        plugin::SceneObject *_object;
        AABB _box;
    };
} // namespace Raytracer
