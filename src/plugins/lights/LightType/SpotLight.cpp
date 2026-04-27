//
// Created by noah on 27/04/2026.
//

#include "SpotLight.hpp"

namespace Raytracer::plugin {

    Color SpotLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                  const math::Matrix<float, 3, 1> &normal) const {
        math::Matrix<float, 3, 1> to_point = (hit_point - _position).normalize();
        float dot = to_point.dot(_light_direction);
        Color color(0, 0, 0);

        if (dot < cos(_light_angle)) {
            return color += _color * dot;
        } else {
            return color;
        }
    }

} // namespace Raytracer::plugin