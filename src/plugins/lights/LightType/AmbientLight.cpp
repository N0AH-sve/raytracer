//
// Created by noah on 28/04/2026.
//

#include "AmbientLight.hpp"

namespace Raytracer::plugin {
    AmbientLight::AmbientLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = std::get<double>(param.value);
                }
            }
        }
    }

    Color AmbientLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                     const math::Matrix<double, 3, 1> &normal,
                                     Color colorObj) const {
        Color c;
        c.setColor((colorObj.r() * static_cast<uint8_t>(_light_intensity) + color().r()),
                   (colorObj.g() * static_cast<uint8_t>(_light_intensity) + color().g()),
                   (colorObj.b() * static_cast<uint8_t>(_light_intensity) + color().b()));
        return c;
    }
} // namespace Raytracer::plugin
