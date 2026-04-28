#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {
    class PointLight : public ILight {
    public:
        PointLight(data::LibData::Data<utils::RawValue> &data);
        ~PointLight() override = default;

        [[nodiscard]] Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                         const math::Matrix<float, 3, 1> &normal) const override;
    };
} // namespace Raytracer::plugin
