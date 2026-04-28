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

    Color DirectionalLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                         const math::Matrix<double, 3, 1> &normal,
                                         Color colorObj) const {
        double dot = _light_direction.dot(normal);
        Color c(0, 0, 0);

        if (dot > 0) {
            c.setColor((colorObj.r() * static_cast<uint8_t>(_light_intensity) * dot + color().r()),
                       (colorObj.g() * static_cast<uint8_t>(_light_intensity) * dot + color().g()),
                       (colorObj.b() * static_cast<uint8_t>(_light_intensity) * dot + color().b()));
            return c;
        }
        return Color{0, 0, 0};
    }

} // namespace Raytracer::plugin