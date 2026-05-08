//
// Created by noah on 28/04/2026.
//

#include "AmbientLight.hpp"

namespace Raytracer::plugin {
    AmbientLight::AmbientLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {
        parseParams(data);
    }

    Color AmbientLight::ambient(const Color &matColor) const {
        return matColor * color() * _light_intensity;
    }

    LightSample AmbientLight::sample(const math::Vec3d &) const {
        return {math::Vec3d{}, 0.0, 0.0, false};
    }
} // namespace Raytracer::plugin
