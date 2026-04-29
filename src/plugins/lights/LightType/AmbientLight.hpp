#pragma once
#include "../ALight.hpp"
#include "LibData.hpp"
#include "plugins/lights/ILight.hpp"
#include "utils/RawValue.hpp"

namespace Raytracer::plugin {

    class AmbientLight : public ALight {
    public:
        [[nodiscard]] bool castsShadows() const override { return false; }
        AmbientLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                         const math::Matrix<double, 3, 1> &normal,
                                         Color colorObj) const override;

    private:
    };

} // namespace Raytracer::plugin
