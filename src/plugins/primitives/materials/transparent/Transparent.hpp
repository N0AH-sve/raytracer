/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Transparent
*/

#pragma once
#include "plugins/primitives/materials/AMaterialDecorator.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Transparent : public AMaterialDecorator<Transparent> {
    public:
        Transparent(data::LibData::Data<utils::RawValue> &data);
        Transparent() = default;
        ~Transparent() = default;

        Color color() const override { return _inner ? _inner->color() : Color{255, 255, 255}; }
        double castsShadow() const override { return _opacity; }

        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec,
                              std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                           const PhongFunc &phong, const TraceFunc &trace) const override;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"opacity", [this](const data::LibData::Data<utils::RawValue> &d) {
                 if (std::holds_alternative<double>(d.value))
                     _opacity = std::clamp(std::get<double>(d.value), 0.0, 1.0);
                 else if (std::holds_alternative<int>(d.value))
                     _opacity = std::clamp(static_cast<double>(std::get<int>(d.value)), 0.0, 1.0);
             }}};
        double _opacity{0.5};
    };
} // namespace Raytracer::plugin
