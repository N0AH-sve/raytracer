#pragma once
#include "../ALight.hpp"

namespace Raytracer::plugin {
    class PointLight : public ALight {
    public:
        PointLight(data::LibData::Data<utils::RawValue> &data);
        ~PointLight() override = default;

        [[nodiscard]] LightSample sample(const math::Vec3d &point) const override;
    };
} // namespace Raytracer::plugin
