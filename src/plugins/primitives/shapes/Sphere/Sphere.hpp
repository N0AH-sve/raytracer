/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Sphere
*/

#pragma once
#include "LibData.hpp"
#include "plugins/primitives/IPrimitives.hpp"
#include "plugins/primitives/shapes/AShapePlugin.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Sphere : public IPrimitives, public AShapePlugin<Sphere> {
    public:
        Sphere(data::LibData::Data<utils::RawValue> &data);
        Sphere() = default;
        ~Sphere() = default;

        double hit(const math::Ray3d &ray) const override;
        double radius() const { return _radius; }
        math::Ray3d getNormal(math::Ray3d &ray) const override;

    protected:
    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"pos", [this](const data::LibData::Data<utils::RawValue> &data) { setPos(data); }},
            {"color", [this](const data::LibData::Data<utils::RawValue> &data) { setColor(data); }},
            {"dir", [this](const data::LibData::Data<utils::RawValue> &data) { setDir(data); }},
            {"r",
             [this](const data::LibData::Data<utils::RawValue> &data) { _radius = std::get<double>(data.value); }}};
        double _radius = 0.0;
    };
} // namespace Raytracer::plugin