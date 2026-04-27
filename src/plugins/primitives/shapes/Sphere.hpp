/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#pragma once
#include "LibData.hpp"
#include "plugins/primitives/IPrimitives.hpp"

namespace Raytracer::plugin {
    class Sphere : public IPrimitives {
    public:
        Sphere(data::LibData::Data<utils::RawValue> &data);
        ~Sphere() = default;

        double hit(const math::Ray3d &ray) const override;
        double radius() const { return _radius; }

    protected:
    private:
        double _radius = 0.0;
    };
} // namespace Raytracer::plugin