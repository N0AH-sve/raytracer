#pragma once

#include "../ALight.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {

    class CircleSpotLight : public ALight {
    public:
        CircleSpotLight(data::LibData::Data<utils::RawValue> &data);

        [[nodiscard]] LightSample sample(const math::Vec3d &point) const override;

    private:
        double _light_angle{25.0};
    };

} // namespace Raytracer::plugin
