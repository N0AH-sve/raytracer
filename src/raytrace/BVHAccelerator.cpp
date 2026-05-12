/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHAccelerator
*/

#include "raytrace/BVHAccelerator.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "raytrace/BVHLeaf.hpp"
#include "raytrace/BVHNode.hpp"
#include <algorithm>

namespace Raytracer {

    static std::unique_ptr<IAccelerator> buildBVH(
        std::vector<std::pair<plugin::SceneObject *, AABB>> &objects, std::size_t start,
        std::size_t end) {
        std::size_t count = end - start;

        AABB box = objects[start].second;
        for (std::size_t i = start + 1; i < end; ++i)
            box = AABB::surrounding(box, objects[i].second);

        if (count == 1)
            return std::make_unique<BVHLeaf>(objects[start].first, objects[start].second);

        if (count == 2) {
            auto left = std::make_unique<BVHLeaf>(objects[start].first, objects[start].second);
            auto right = std::make_unique<BVHLeaf>(objects[start + 1].first, objects[start + 1].second);
            return std::make_unique<BVHNode>(std::move(left), std::move(right), box);
        }

        int axis = box.longestAxis();
        std::sort(objects.begin() + static_cast<long>(start),
                  objects.begin() + static_cast<long>(end),
                  [axis](const auto &a, const auto &b) {
                      return a.second.centroid().data[axis][0] < b.second.centroid().data[axis][0];
                  });

        std::size_t mid = start + count / 2;
        auto left = buildBVH(objects, start, mid);
        auto right = buildBVH(objects, mid, end);
        return std::make_unique<BVHNode>(std::move(left), std::move(right), box);
    }

    BVHAccelerator::BVHAccelerator(const ObjectList &objects) {
        std::vector<plugin::SceneObject *> unboundedObjects;
        std::vector<std::pair<plugin::SceneObject *, AABB>> bounded;

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            auto bbox = sceneObj->shape()->boundingBox();
            if (bbox)
                bounded.emplace_back(sceneObj, *bbox);
            else
                unboundedObjects.push_back(sceneObj);
        }

        _unbounded = LinearAccelerator(std::move(unboundedObjects));
        if (!bounded.empty())
            _tree = buildBVH(bounded, 0, bounded.size());
    }

    std::optional<HitRecord> BVHAccelerator::hit(const math::Ray3d &ray, double tMin,
                                                   double tMax) const {
        std::optional<HitRecord> closest;
        double tCurMax = tMax;

        if (_tree) {
            closest = _tree->hit(ray, tMin, tCurMax);
            if (closest)
                tCurMax = closest->t;
        }
        auto unboundedHit = _unbounded.hit(ray, tMin, tCurMax);
        return unboundedHit ? unboundedHit : closest;
    }

} // namespace Raytracer
