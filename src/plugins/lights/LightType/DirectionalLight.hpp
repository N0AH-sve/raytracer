#pragma once
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {
    class DirectionalLight {

    public:
        virtual Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                   const math::Matrix<float, 3, 1> &normal) const = 0;
    };
} // namespace Raytracer::plugin