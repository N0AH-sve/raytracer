//
// Created by noah on 27/04/2026.
//

#include "CircleSpotLight.hpp"

namespace Raytracer::plugin {

    CircleSpotLight::CircleSpotLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = std::get<double>(param.value);
                }
                if (param.name == "angle") {
                    _light_angle = std::get<double>(param.value);
                }
            }
        }
    }

    Color CircleSpotLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                  const math::Matrix<float, 3, 1> &normal) const {
        math::Matrix<float, 3, 1> to_point = (hit_point - _position).normalize();
        float dot = to_point.dot(_light_direction);
        Color color(0, 0, 0);

        if (dot < cos(_light_angle)) {
            return color;
        } else {
            return color += _color * dot;
        }
    }

} // namespace Raytracer::plugin