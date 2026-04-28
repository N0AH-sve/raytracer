#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class SquareSpotLight : public ILight {
    public:
        SquareSpotLight(data::LibData::Data<utils::RawValue> &data);
        Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                           const math::Matrix<double, 3, 1> &normal,
                           Color colorObj) const override;

        void setX(double x, math::Matrix<double, 3, 1>& a) { a.data[0][0] = (double)x; }
        void setY(double y, math::Matrix<double, 3, 1>& a) { a.data[1][0] = (double)y; }
        void setZ(double z, math::Matrix<double, 3, 1>& a) { a.data[2][0] = (double)z; }
        void setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &a);

    private:
        double _light_angle{0};
        math::Matrix<double, 2, 1> _u;
        math::Matrix<double, 2, 1> _v;
    };

} // namespace Raytracer::plugin
