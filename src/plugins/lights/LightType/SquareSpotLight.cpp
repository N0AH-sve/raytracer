//
// Created by noah on 27/04/2026.
//

#include "SquareSpotLight.hpp"

namespace Raytracer::plugin {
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
