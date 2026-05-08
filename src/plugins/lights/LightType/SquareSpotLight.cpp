//
// Created by noah on 27/04/2026.
//

#include "SquareSpotLight.hpp"
#include <cmath>
#include <numbers>
namespace Raytracer::plugin {

    double rawValueToDouble(const utils::RawValue &value) {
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

    SquareSpotLight::SquareSpotLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {
        _setters.insert({"angle", [this](const data::LibData::Data<utils::RawValue> &d) {
            _light_angle = rawValueToDouble(d.value);
        }});
        _setters.insert({"length", [this](const data::LibData::Data<utils::RawValue> &d) {
            setLine(d, _u);
        }});
        _setters.insert({"high", [this](const data::LibData::Data<utils::RawValue> &d) {
            setLine(d, _v);
        }});
        parseParams(data);
    }

    LightSample SquareSpotLight::sample(const math::Vec3d &point) const {
        auto [toLightDir, dist] = toLight(point);
        double depth = -toLightDir.dot(dir().normalized()); // positive when hit is in front of spotlight
        if (depth <= 0.0)
            return {toLightDir, dist, 0.0, false};
        double x = toLightDir.dot(_u) / depth;
        double y = toLightDir.dot(_v) / depth;
        double s = std::tan(_light_angle * std::numbers::pi / 180.0);
        if (s < std::abs(x) || s < std::abs(y))
            return {toLightDir, dist, 0.0, false};
        return {toLightDir, dist, _light_intensity, true};
    }
} // namespace Raytracer::plugin
