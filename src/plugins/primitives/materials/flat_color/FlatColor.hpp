/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FlatColor
*/

#pragma once
#include "plugins/primitives/materials/AMaterial.hpp"
#include "utils/Color.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class FlatColor : public AMaterial<FlatColor> {
    public:
        FlatColor(data::LibData::Data<utils::RawValue> &data);
        FlatColor() = default;
        ~FlatColor() = default;

        Color color() const override { return _color; }
        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in,
                           const HitRecord &rec,
                           const PhongFunc &phong,
                           const TraceFunc &trace) const override;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"color", [this](const data::LibData::Data<utils::RawValue> &data) { _color.setColor(data); }}};
        Color _color;
    };
} // namespace Raytracer::plugin