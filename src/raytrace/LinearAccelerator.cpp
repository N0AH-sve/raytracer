/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** LinearAccelerator
*/

#include "raytrace/LinearAccelerator.hpp"
#include "plugins/primitives/SceneObject.hpp"

namespace Raytracer {

    LinearAccelerator::LinearAccelerator(std::vector<plugin::SceneObject *> objects)
        : _objects(std::move(objects)) {}

    std::optional<HitRecord> LinearAccelerator::hit(const math::Ray3d &ray, double tMin,
                                                     double tMax) const {
        HitRecord closest;
        bool hitAnything = false;

        for (auto *sceneObj : _objects) {
            if (!sceneObj->shape())
                continue;
            HitRecord tempRec;
            if (sceneObj->shape()->hit(ray, tMin, tMax, tempRec)) {
                hitAnything = true;
                tMax = tempRec.t;
                tempRec.object = sceneObj;
                closest = tempRec;
            }
        }
        return hitAnything ? std::optional<HitRecord>{closest} : std::nullopt;
    }

} // namespace Raytracer
