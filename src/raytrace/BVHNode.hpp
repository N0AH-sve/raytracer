/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHNode
*/

#pragma once
#include "raytrace/AABB.hpp"
#include "raytrace/IAccelerator.hpp"
#include <memory>

namespace Raytracer {
    class BVHNode : public IAccelerator {
    public:
        BVHNode(std::unique_ptr<IAccelerator> left, std::unique_ptr<IAccelerator> right,
                const AABB &box)
            : _left(std::move(left)), _right(std::move(right)), _box(box) {}

        std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                     double tMax) const override {
            if (!_box.hit(ray, tMin, tMax))
                return std::nullopt;
            auto leftHit = _left->hit(ray, tMin, tMax);
            auto rightHit = _right->hit(ray, tMin, leftHit ? leftHit->t : tMax);
            return rightHit ? rightHit : leftHit;
        }

    private:
        std::unique_ptr<IAccelerator> _left;
        std::unique_ptr<IAccelerator> _right;
        AABB _box;
    };
} // namespace Raytracer
