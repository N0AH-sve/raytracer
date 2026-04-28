//
// Created by noah on 27/04/2026.
//

#include "SquareSpotLight.hpp"

namespace Raytracer::plugin {

    void SquareSpotLight::setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &a) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                setX(std::get<double>(param.value), a);
                return;
            } else if (param.name == "y") {
                setY(std::get<double>(param.value), a);
                return;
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

    Color SquareSpotLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                       const math::Matrix<double, 3, 1> &normal,
                       Color colorObj) const {
        auto light_dir = (pos() - hit_point).normalized();
        double z = light_dir.dot(normal);
        Color res(0, 0, 0);

        if (z <= 0) {
            return Color{0, 0, 0};
        }
        double x = 1 / z * (light_dir.dot(_u));
        double y = 1 / z * (light_dir.dot(_v));
        double s = std::tan(_light_angle * M_PI / 180.0);
        if (s < std::abs(x) || s < std::abs(y)) {
            return Color{0, 0, 0};
        }
        res = color() * z * colorObj * _light_intensity;
        return res;
    }
} // namespace Raytracer::plugin
