//
// Created by noah on 24/04/2026.
//

#include "PointLight.hpp"

namespace Raytracer::plugin {
    PointLight::PointLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {
        parseParams(data);
    }

    LightSample PointLight::sample(const math::Vec3d &point) const {
        auto [dir, dist] = toLight(point);
        return {dir, dist, _light_intensity, true};
    }

} // namespace Raytracer::plugin