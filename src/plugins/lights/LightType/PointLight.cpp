//
// Created by noah on 24/04/2026.
//

#include "PointLight.hpp"

namespace Raytracer::plugin {

    Color PointLight::computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                   const math::Matrix<float, 3, 1> &normal) const  {
        auto light_dir = (_position - hit_point).normalize();
        float dot = light_dir.dot(normal);
        Color color(0, 0, 0);

        if (dot >= 0) {
            return color += _color * dot;
        }
        return color;
    }

} // namespace Raytracer::plugin