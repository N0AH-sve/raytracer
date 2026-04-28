#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class SquareSpotLight : public ILight {
    public:
        SquareSpotLight(data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                         const math::Matrix<float, 3, 1> &normal) const override;

        void setX(double x, math::Matrix<float, 3, 1>& a) { a.data[0][0] = (float)x; }
        void setY(double y, math::Matrix<float, 3, 1>& a) { a.data[1][0] = (float)y; }
        void setZ(double z, math::Matrix<float, 3, 1>& a) { a.data[2][0] = (float)z; }
        void setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<float, 3, 1> &a);

    private:
        float _light_angle{0};
        math::Matrix<float, 3, 1> _u;
        math::Matrix<float, 3, 1> _v;
    };

} // namespace Raytracer::plugin
