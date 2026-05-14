/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AmbientOcclusionLight
*/

#include "AmbientOcclusionLight.hpp"
#include "utils/FuncObject.hpp"
#include <cmath>
#include <numbers>
#include <random>

namespace Raytracer::plugin {

    static math::Vec3d cosineWeightedHemisphere(const math::Vec3d &normal, std::mt19937 &rng) {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        double u1 = dist(rng);
        double u2 = dist(rng);

        // Malley's method
        double r = std::sqrt(u1);
        double phi = 2.0 * std::numbers::pi * u2;
        double x = r * std::cos(phi);
        double y = r * std::sin(phi);
        double z = std::sqrt(std::max(0.0, 1.0 - u1));

        // Build tangent/bitangent from normal
        math::Vec3d up = std::abs(normal.data[0][0]) > 0.9
                             ? math::makeVec<double, 3>({0.0, 1.0, 0.0})
                             : math::makeVec<double, 3>({1.0, 0.0, 0.0});
        math::Vec3d tangent = up.cross(normal).normalized();
        math::Vec3d bitangent = normal.cross(tangent);

        return tangent * x + bitangent * y + normal * z;
    }

    AmbientOcclusionLight::AmbientOcclusionLight(data::LibData::Data<utils::RawValue> &data)
        : ALight(data) {
        std::map<std::string, utils::FuncObject> setters = {
            {"samples", [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<int>(d.value))
                    _samples = std::get<int>(d.value);
                else if (std::holds_alternative<double>(d.value))
                    _samples = static_cast<int>(std::get<double>(d.value));
            }},
            {"radius", [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))
                    _radius = std::get<double>(d.value);
                else if (std::holds_alternative<int>(d.value))
                    _radius = static_cast<double>(std::get<int>(d.value));
            }},
        };
        utils::applySetters(data, setters);
        parseParams(data);
    }

    Color AmbientOcclusionLight::ambientTerm(const math::Vec3d &, const math::Vec3d &normal,
                                              const Color &matColor,
                                              const ShadowFn &shadowFn) const {
        thread_local std::mt19937 rng{std::random_device{}()};

        int unoccluded = 0;
        for (int i = 0; i < _samples; ++i) {
            math::Vec3d dir = cosineWeightedHemisphere(normal, rng);
            if (shadowFn(dir, _radius) < 1.0)
                unoccluded++;
        }
        double ao = static_cast<double>(unoccluded) / static_cast<double>(_samples);
        return matColor * color() * (ao * _light_intensity);
    }

} // namespace Raytracer::plugin
