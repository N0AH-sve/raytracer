/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHNode
*/

#include "raytrace/BVHNode.hpp"

namespace Raytracer {

    BVHNode::BVHNode(std::unique_ptr<IAccelerator> left, std::unique_ptr<IAccelerator> right,
                     const AABB &box)
        : _left(std::move(left)), _right(std::move(right)), _box(box) {}

    std::optional<HitRecord> BVHNode::hit(const math::Ray3d &ray, double tMin,
                                           double tMax) const {
        if (!_box.hit(ray, tMin, tMax))
            return std::nullopt;
        auto leftHit = _left->hit(ray, tMin, tMax);
        auto rightHit = _right->hit(ray, tMin, leftHit ? leftHit->t : tMax);
        return rightHit ? rightHit : leftHit;
    }

} // namespace Raytracer
