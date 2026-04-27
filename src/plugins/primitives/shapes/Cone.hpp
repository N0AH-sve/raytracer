/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cone
*/

#pragma once
#include "LibData.hpp"
#include "plugins/primitives/IPrimitives.hpp"

namespace Raytracer::plugin {
    class Cone : public IPrimitives {
    public:
        Cone(data::LibData::Data<utils::RawValue> &data);
        ~Cone() = default;

        double radius() const { return _radius; }
        double height() const { return _height; }
        double hit(const math::Ray3d &ray) const override;

    private:
        double _radius = 0.0;
        double _height = 0.0;
    };
} // namespace Raytracer::plugin