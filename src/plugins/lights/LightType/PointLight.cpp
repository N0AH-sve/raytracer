//
// Created by noah on 24/04/2026.
//

#include "PointLight.hpp"

namespace Raytracer::plugin {

    Color PointLight::computeLight(const math::Matrix<float, 3, 1> &hit_point, const math::Matrix<float, 3, 1> &normal) {
        return _color;
    }

}