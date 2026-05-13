/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AmbientOcclusionLight
*/

#pragma once

#include "../ALight.hpp"
#include "parsing/LibData.hpp"
#include "utils/RawValue.hpp"
#include <limits>

namespace Raytracer::plugin {

    class AmbientOcclusionLight : public ALight {
    public:
        AmbientOcclusionLight(data::LibData::Data<utils::RawValue> &data);

        [[nodiscard]] bool castsShadows() const override { return false; }
        [[nodiscard]] LightSample sample(const math::Vec3d &) const override {
            return {math::Vec3d{}, 0.0, 0.0, false};
        }
        [[nodiscard]] Color ambientTerm(const math::Vec3d &point, const math::Vec3d &normal,
                                        const Color &matColor,
                                        const ShadowFn &shadowFn) const override;

    private:
        int _samples{16};
        double _radius{std::numeric_limits<double>::infinity()};
    };

} // namespace Raytracer::plugin
