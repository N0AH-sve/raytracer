/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVHAccelerator
*/

#pragma once
#include "IObject.hpp"
#include "raytrace/IAccelerator.hpp"
#include "raytrace/LinearAccelerator.hpp"
#include <memory>
#include <vector>

namespace Raytracer {
    class BVHAccelerator : public IAccelerator {
    public:
        using ObjectList = std::vector<IObject *>;

        explicit BVHAccelerator(const ObjectList &objects);

        std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                     double tMax) const override;

    private:
        std::unique_ptr<IAccelerator> _tree;
        LinearAccelerator _unbounded;
    };
} // namespace Raytracer
