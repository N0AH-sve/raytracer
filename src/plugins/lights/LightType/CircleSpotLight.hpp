#pragma once

#include "math/Matrix.hpp"
#include "plugins/lights/ILight.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {

    class CircleSpotLight : public ILight {
        public:
        CircleSpotLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                               const math::Matrix<float, 3, 1> &normal) const override;

        private:
            float _light_angle{25.0};

    };

} // namespace Raytracer::plugin

