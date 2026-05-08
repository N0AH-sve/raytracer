/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Specular
*/

#pragma once
#include "parsing/LibData.hpp"
#include "plugins/primitives/materials/AMaterialDecorator.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Specular : public AMaterialDecorator<Specular> {
    public:
        Specular(data::LibData::Data<utils::RawValue> &data);
        Specular() = default;
        ~Specular() = default;

        Color shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                           const PhongFunc &phong, const TraceFunc &trace) const override;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"shininess", [this](const data::LibData::Data<utils::RawValue> &d) {
                _shininess = std::get<double>(d.value);
            }},
        };
        double _shininess = 32.0;
    };
} // namespace Raytracer::plugin
