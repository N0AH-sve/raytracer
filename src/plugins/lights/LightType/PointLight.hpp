#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {
    class PointLight : public ILight {
    public:
        //PointLight();
        ~PointLight() override = default;

        Color computeLight(const math::Matrix<float, 3, 1> &hit_point, const math::Matrix<float, 3, 1> &normal);
    };
} // namespace Raytracer::plugin
