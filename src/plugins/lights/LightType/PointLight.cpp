//
// Created by noah on 24/04/2026.
//

#include "PointLight.hpp"

namespace Raytracer::plugin {
    PointLight::PointLight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters) {
            for (const auto &param : light.parameters) {
                if (param.name == "intensity") {
                    _light_intensity = std::get<double>(param.value);
                }
            }
        }
    }

    Color PointLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                   const math::Matrix<double, 3, 1> &normal,
                                   Color colorObj) const
    {
        auto dir = (pos() - hit_point).normalized();
        double dot = dir.dot(normal);
        Color res = {0,0,0};
        if (dot > 0) {
            return colorObj * color() * dot * _light_intensity;
        }
        return res;
    }

} // namespace Raytracer::plugin