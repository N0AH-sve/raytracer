/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Perlin
*/

#pragma once
#include "plugins/primitives/materials/AMaterial.hpp"
#include "utils/Color.hpp"
#include "utils/FuncObject.hpp"
#include "utils/PerlinNoise.hpp"
#include <map>
#include <string>

namespace Raytracer::plugin {
    class Perlin : public AMaterial<Perlin> {
    public:
        Perlin(data::LibData::Data<utils::RawValue> &data);
        Perlin() = default;
        ~Perlin() = default;

        Color color() const override { return _color1; }
        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec,
                              std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                           const PhongFunc &phong, const TraceFunc &trace) const override;

    private:
        Color sample(const math::Vec3d &point) const;

        std::map<std::string, utils::FuncObject> _setters = {
            {"color1",      [this](const data::LibData::Data<utils::RawValue> &d) { _color1.setColor(d); }},
            {"color2",      [this](const data::LibData::Data<utils::RawValue> &d) { _color2.setColor(d); }},
            {"scale",       [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))      _scale = std::get<double>(d.value);
                else if (std::holds_alternative<int>(d.value))    _scale = std::get<int>(d.value);
            }},
            {"octaves",     [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<int>(d.value))         _octaves = std::get<int>(d.value);
                else if (std::holds_alternative<double>(d.value)) _octaves = static_cast<int>(std::get<double>(d.value));
            }},
            {"persistence", [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))      _persistence = std::get<double>(d.value);
                else if (std::holds_alternative<int>(d.value))    _persistence = std::get<int>(d.value);
            }},
            {"lacunarity",  [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))      _lacunarity = std::get<double>(d.value);
                else if (std::holds_alternative<int>(d.value))    _lacunarity = std::get<int>(d.value);
            }},
            {"seed",        [this](const data::LibData::Data<utils::RawValue> &d) {
                unsigned s = 42;
                if (std::holds_alternative<int>(d.value))         s = static_cast<unsigned>(std::get<int>(d.value));
                else if (std::holds_alternative<double>(d.value)) s = static_cast<unsigned>(std::get<double>(d.value));
                _noise = utils::PerlinNoise(s);
            }},
            {"mode",        [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<std::string>(d.value))
                    _turbulence = (std::get<std::string>(d.value) == "turbulence");
            }},
        };

        Color _color1{255, 255, 255};
        Color _color2{0, 0, 0};
        double _scale{1.0};
        int    _octaves{4};
        double _persistence{0.5};
        double _lacunarity{2.0};
        utils::PerlinNoise _noise{42};
        bool _turbulence{false};
    };
} // namespace Raytracer::plugin
