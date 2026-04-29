//
// Created by noah on 27/04/2026.
//

#include "SquareSpotLight.hpp"
#include <cmath>
#include <numbers>
namespace Raytracer::plugin {

    double rawValueToDouble(const utils::RawValue &value)
    {
        if (const auto *doubleValue = std::get_if<double>(&value)) {
            return *doubleValue;
        }
        if (const auto *intValue = std::get_if<int>(&value)) {
            return static_cast<double>(*intValue);
        }
        throw std::bad_variant_access();
    }

    void SquareSpotLight::setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &a) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                setX(rawValueToDouble(param.value), a);
            } else if (param.name == "y") {
                setY(rawValueToDouble(param.value), a);
            }
        }
    }

    SquareSpotLight::SquareSpotLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = rawValueToDouble(param.value);
                }
                if (param.name == "angle") {
                    _light_angle = rawValueToDouble(param.value);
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
        double s = std::tan(_light_angle * std::numbers::pi / 180.0);
        if (s < std::abs(x) || s < std::abs(y)) {
            return Color{0, 0, 0};
        }
        res = color() * z * colorObj * _light_intensity;
        return res;
    }
} // namespace Raytracer::plugin
