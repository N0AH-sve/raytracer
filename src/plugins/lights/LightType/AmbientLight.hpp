#pragma once
#include "../ALight.hpp"
#include "parsing/LibData.hpp"
#include "utils/RawValue.hpp"

namespace Raytracer::plugin {

    class AmbientLight : public ALight {
    public:
        AmbientLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] bool castsShadows() const override { return false; }
        [[nodiscard]] Color ambient(const Color &matColor) const override;

        [[nodiscard]] LightSample sample(const math::Vec3d &point) const override;
    };

} // namespace Raytracer::plugin
