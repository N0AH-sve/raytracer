//
// Created by noah on 24/04/2026.
//

#include "DirectionalLight.hpp"
#include <limits>

namespace Raytracer::plugin {

    DirectionalLight::DirectionalLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {
        setDir(data);
        parseParams(data);
    }

    LightSample DirectionalLight::sample(const math::Vec3d &) const {
        return {dir().normalized(), std::numeric_limits<double>::infinity(), _light_intensity, true};
    }

} // namespace Raytracer::plugin