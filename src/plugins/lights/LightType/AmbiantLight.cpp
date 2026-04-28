//
// Created by noah on 28/04/2026.
//

#include "AmbiantLight.hpp"

namespace Raytracer::plugin {
    Color AmbiantLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                     const math::Matrix<float, 3, 1> &normal) const {
        return _color * _intensity;
    }
} // plugin
