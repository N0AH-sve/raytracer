#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class AmbientLight : public ILight {
        public:
        [[nodiscard]] Color computeLight(const math::Matrix<float, 3, 1> &hit_point, const math::Matrix<float, 3, 1> &normal) const override;
    private:
        float _intensity{1.0};
    };

} // namespace Raytracer
