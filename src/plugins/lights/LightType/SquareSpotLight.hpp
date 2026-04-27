#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class SquareSpotLight : public ILight {
    public:
        [[nodiscard]] Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                         const math::Matrix<float, 3, 1> &normal) const override;

    private:
        math::Matrix<float, 3, 1> _light_direction;
        std::uint32_t _light_angle{0};
        math::Matrix<float, 3, 1> _u;
        math::Matrix<float, 3, 1> _v;
    };

} // namespace Raytracer::plugin
