/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHLeaf
*/

#include "raytrace/BVHLeaf.hpp"
#include "plugins/primitives/SceneObject.hpp"

namespace Raytracer {

    BVHLeaf::BVHLeaf(plugin::SceneObject *object, const AABB &box)
        : _object(object), _box(box) {}

    std::optional<HitRecord> BVHLeaf::hit(const math::Ray3d &ray, double tMin,
                                           double tMax) const {
        if (!_box.hit(ray, tMin, tMax))
            return std::nullopt;
        HitRecord rec;
        if (!_object->shape()->hit(ray, tMin, tMax, rec))
            return std::nullopt;
        rec.object = _object;
        return rec;
    }

} // namespace Raytracer
