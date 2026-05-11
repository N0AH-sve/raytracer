/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AIntegrator
*/

#include "raytrace/AIntegrator.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include <limits>

namespace Raytracer {

    std::optional<HitRecord> AIntegrator::intersect(const math::Ray3d &ray,
                                                     const ObjectList &objects) const {
        HitRecord closest;
        double tMax = std::numeric_limits<double>::infinity();
        bool hitAnything = false;

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            HitRecord tempRec;
            if (sceneObj->shape()->hit(ray, 0.001, tMax, tempRec)) {
                hitAnything = true;
                tMax = tempRec.t;
                tempRec.object = sceneObj;
                closest = tempRec;
            }
        }
        return hitAnything ? std::optional<HitRecord>{closest} : std::nullopt;
    }

    bool AIntegrator::inShadow(const math::Vec3d &point, const math::Vec3d &dir, double distance,
                                const ObjectList &objects) const {
        auto orig = math::makePoint<double, 3>({point.data[0][0], point.data[1][0], point.data[2][0]});
        math::Ray3d shadowRay(orig, dir);

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            HitRecord rec;
            if (sceneObj->shape()->hit(shadowRay, 0.001, distance - 0.001, rec))
                return true;
        }
        return false;
    }

} // namespace Raytracer
