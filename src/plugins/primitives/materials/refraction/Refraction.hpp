/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Refraction
*/

#pragma once
#include "plugins/primitives/materials/AMaterialDecorator.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    class Refraction : public AMaterialDecorator<Refraction> {
    public:
        Refraction(data::LibData::Data<utils::RawValue> &data);
        Refraction() = default;
        ~Refraction() = default;

        Color color() const override { return _inner ? _inner->color() : Color{255, 255, 255}; }
        double castsShadow() const override { return 0.0; }

        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec,
                              std::mt19937 &rng) const override;
        Color shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                           const PhongFunc &phong, const TraceFunc &trace) const override;

    private:
        static double schlick(double cosTheta, double ior);
        static math::Vec3d reflect(const math::Vec3d &d, const math::Vec3d &n);
        static math::Vec3d refract(const math::Vec3d &d, const math::Vec3d &n, double etaRatio);

        std::map<std::string, utils::FuncObject> _setters = {
            {"ior", [this](const data::LibData::Data<utils::RawValue> &d) {
                 if (std::holds_alternative<double>(d.value))
                     _ior = std::get<double>(d.value);
                 else if (std::holds_alternative<int>(d.value))
                     _ior = static_cast<double>(std::get<int>(d.value));
             }}};
        double _ior{1.5};
    };
} // namespace Raytracer::plugin
