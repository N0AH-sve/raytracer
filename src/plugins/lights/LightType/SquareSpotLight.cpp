//
// Created by noah on 27/04/2026.
//

#include "SquareSpotLight.hpp"

namespace Raytracer::plugin {

    void SquareSpotLight::setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<float, 3, 1> &a) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                setX(std::get<double>(param.value), a);
            } else if (param.name == "y") {
                setY(std::get<double>(param.value), a);
            } else if (param.name == "z") {
                setZ(std::get<double>(param.value), a);
            }
        }
    }

    SquareSpotLight::SquareSpotLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = std::get<double>(param.value);
                }
                if (param.name == "angle") {
                    _light_angle = std::get<double>(param.value);
                }
                if (param.name == "length") {
                    setLine(param, _u);
                }
                if (param.name == "high") {
                    setLine(param, _v);
                }
            }
        }
    }
    Color SquareSpotLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                        const math::Matrix<float, 3, 1> &normal) const {
        _light_direction = (_position - hit_point).normalize();
        Color color(0, 0, 0);
        float z = _light_direction.dot(normal);

        if (z <= 0) {
            return color;
        }
        float x = 1 / z * (_light_direction.dot(_u));
        float y = 1 / z * (_light_direction.dot(_v));
        double s = std::tan(_light_angle);
        if (s < std::abs(x) || s < std::abs(y)) {
            return color = _color * z;
        }
        return color;
    }

} // namespace Raytracer::plugin
