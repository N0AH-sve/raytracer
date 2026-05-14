/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Checkerboard
*/

#pragma once
#include "plugins/primitives/materials/AMaterial.hpp"
#include "utils/Color.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Checkerboard : public AMaterial<Checkerboard> {
    public:
        Checkerboard(data::LibData::Data<utils::RawValue> &data);
        Checkerboard() = default;
        ~Checkerboard() = default;

        Color color() const override { return _color1; }
        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec,
                              std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                           const PhongFunc &phong, const TraceFunc &trace) const override;

    private:
        Color select(const math::Vec3d &point) const;

        std::map<std::string, utils::FuncObject> _setters = {
            {"color1", [this](const data::LibData::Data<utils::RawValue> &d) { _color1.setColor(d); }},
            {"color2", [this](const data::LibData::Data<utils::RawValue> &d) { _color2.setColor(d); }},
            {"scale",  [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))
                    _scale = std::get<double>(d.value);
                else if (std::holds_alternative<int>(d.value))
                    _scale = static_cast<double>(std::get<int>(d.value));
            }}
        };

        Color _color1{255, 255, 255};
        Color _color2{0, 0, 0};
        double _scale{1.0};
    };
} // namespace Raytracer::plugin
