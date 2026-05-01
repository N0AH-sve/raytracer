/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPrimitives
*/

#pragma once

#include "IObject.hpp"
#include "math/Ray.hpp"

namespace Raytracer::plugin {
    class IShape : public virtual IObject {
    public:
        virtual ~IShape() = default;

        virtual double hit(const math::Ray3d &ray) const = 0;

        virtual math::Ray3d getNormal(math::Ray3d &ray) const = 0;

    protected:
    private:
    };
} // namespace Raytracer::plugin