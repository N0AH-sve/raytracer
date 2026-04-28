//
// Created by noah on 24/04/2026.
//

#include "DirectionalLight.hpp"

#include "plugins/IPlugin.hpp"
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    DirectionalLight::DirectionalLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = std::get<double>(param.value);
                }
            }
        }
    }

    Color DirectionalLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                         const math::Matrix<float, 3, 1> &normal) const {
        float dot = _light_direction.dot(normal);
        Color color(0, 0, 0);

        if (dot >= 0.95) {
            return color += _color * dot;
        }
        return color;
    }

} // namespace Raytracer::plugin