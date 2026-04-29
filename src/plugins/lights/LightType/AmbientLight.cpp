//
// Created by noah on 28/04/2026.
//

#include "AmbientLight.hpp"

namespace Raytracer::plugin {
    AmbientLight::AmbientLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {}

    Color AmbientLight::computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                     const math::Matrix<double, 3, 1> &normal,
                                     Color colorObj) const {
        return (colorObj * color() * _light_intensity);
    }
} // namespace Raytracer::plugin
