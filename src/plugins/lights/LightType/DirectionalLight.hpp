#pragma once
#include "../ALight.hpp"
#include "math/Matrix.hpp"
#include "plugins/lights/ILight.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {
    class DirectionalLight : public ALight {

    public:
        DirectionalLight(data::LibData::Data<utils::RawValue> &data);
        Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                           const math::Matrix<double, 3, 1> &normal,
                           Color colorObj) const override;
    };
} // namespace Raytracer::plugin