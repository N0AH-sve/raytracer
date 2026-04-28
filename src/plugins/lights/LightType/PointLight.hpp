#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {
    class PointLight : public ILight {
    public:
        PointLight(data::LibData::Data<utils::RawValue> &data);
        ~PointLight() override = default;

        Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                           const math::Matrix<double, 3, 1> &normal,
                           Color colorObj) const override;
    };
} // namespace Raytracer::plugin
