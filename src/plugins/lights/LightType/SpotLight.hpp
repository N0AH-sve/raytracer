#pragma once

#include "math/Matrix.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {

    class SpotLight {
        public:
        Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                               const math::Matrix<float, 3, 1> &normal) const;

        private:
            math::Matrix<float, 3, 1> _light_direction;
            std::uint32_t _light_angle{0};

    };

} // namespace Raytracer::plugin

