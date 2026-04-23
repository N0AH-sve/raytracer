/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPrimitives
*/

#pragma once

#include "math/Ray.hpp"
#include "IObject.hpp"

namespace Raytracer::plugin {
    class IPrimitives : public virtual IObject {
    public:
        virtual ~IPrimitives() = default;

        virtual double hit(const math::Ray3d &ray) const = 0;
    protected:
    private:
    };
}