#pragma once
#include "../ALight.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {
    class DirectionalLight : public ALight {
    public:
        DirectionalLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] bool castsShadows() const override { return false; }

        [[nodiscard]] LightSample sample(const math::Vec3d &point) const override;
    };
} // namespace Raytracer::plugin