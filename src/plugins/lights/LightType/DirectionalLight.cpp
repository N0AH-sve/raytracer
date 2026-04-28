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
            return;
        }
    }

    Color DirectionalLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                         const math::Matrix<double, 3, 1> &normal,
                                         Color colorObj) const {
        double dot = _light_direction.normalized().dot(normal);

        if (dot > 0)
            return colorObj * color() * (_light_intensity * dot);
        return Color(0, 0, 0);
    }

} // namespace Raytracer::plugin