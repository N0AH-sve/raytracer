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

    Color CircleSpotLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                  const math::Matrix<double, 3, 1> &normal, Color colorObj) const {
        math::Matrix<double, 3, 1> to_point = (hit_point - pos()).normalized();
        double dot = to_point.dot(_light_direction);
        Color c(0, 0, 0);

        if (dot < cos(_light_angle)) {
            return Color{0,0,0};
        } else {
            c.setColor((colorObj.r() * static_cast<uint8_t>(_light_intensity) * dot + color().r()),
                   (colorObj.g() * static_cast<uint8_t>(_light_intensity) * dot + color().g()),
                   (colorObj.b() * static_cast<uint8_t>(_light_intensity) * dot + color().b()));
            return c;
        }
    }

} // namespace Raytracer::plugin