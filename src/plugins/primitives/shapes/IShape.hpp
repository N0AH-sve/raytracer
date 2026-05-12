/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPrimitives
*/

#pragma once

#include "IObject.hpp"
#include "math/Ray.hpp"
#include "raytrace/AABB.hpp"
#include "raytrace/HitRecord.hpp"
#include <optional>

namespace Raytracer::plugin {
    class IShape : public virtual IObject {
    public:
        virtual ~IShape() = default;

        virtual bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const = 0;
        virtual std::optional<AABB> boundingBox() const { return std::nullopt; }

        using TransformMatrix = Raytracer::math::Mat4d;
        virtual void bakeTransformation(const TransformMatrix &matrix) = 0;
    };
} // namespace Raytracer::plugin