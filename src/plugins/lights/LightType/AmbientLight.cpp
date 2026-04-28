//
// Created by noah on 28/04/2026.
//

#include "AmbientLight.hpp"

namespace Raytracer::plugin {
    AmbientLight::AmbientLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _intensity = param.value;
                }
                if (param.name == "light_angle") {
                    _light_angle = param.value;
                }
            }
        }
    }

    Color AmbientLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                     const math::Matrix<float, 3, 1> &normal) const {
        return _color * _intensity;
    }
} // namespace Raytracer::plugin
