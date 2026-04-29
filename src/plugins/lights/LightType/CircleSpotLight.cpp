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
                                        const math::Matrix<double, 3, 1> &normal,
                                        Color colorObj) const {
        math::Matrix<double, 3, 1> to_point = (hit_point - pos()).normalized();
        double cone_dot = to_point.dot(dir().normalized());
        double diffuse_dot = (-to_point).dot(normal);

        if (cone_dot < cos(_light_angle * std::numbers::pi / 180.0) || diffuse_dot <= 0)
            return Color{0, 0, 0};
        return colorObj * color() * (_light_intensity * diffuse_dot);
    }

} // namespace Raytracer::plugin