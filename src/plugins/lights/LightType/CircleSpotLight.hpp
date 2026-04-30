#pragma once

#include "../ALight.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {

    class CircleSpotLight : public ALight {
    public:
        CircleSpotLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                         const math::Matrix<double, 3, 1> &normal,
                                         Color colorObj) const override;

    private:
        double _light_angle{25.0};
    };

} // namespace Raytracer::plugin
