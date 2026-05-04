/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Metallic
*/

#pragma once
#include "plugins/primitives/materials/AMaterialDecorator.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Metallic : public AMaterialDecorator<Metallic> {
    public:
        Metallic(data::LibData::Data<utils::RawValue> &data);
        Metallic() = default;
        ~Metallic() = default;

        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in,
                           const HitRecord &rec,
                           const PhongFunc &phong,
                           const TraceFunc &trace) const override;

    private:
        [[nodiscard]] math::Vec3d reflectDir(const math::Ray3d &in, const HitRecord &rec) const;

        std::map<std::string, utils::FuncObject> _setters = {
            {"fuzz", [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _fuzz = std::clamp(std::get<double>(data.value), 0.0, 1.0);
             }}};
        double _fuzz{0.0};
    };
} // namespace Raytracer::plugin
