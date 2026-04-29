#pragma once
#include "../ALight.hpp"
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class SquareSpotLight : public ALight {
    public:
        SquareSpotLight(data::LibData::Data<utils::RawValue> &data);
        Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                           const math::Matrix<double, 3, 1> &normal,
                           Color colorObj) const override;

        static void setX(double x, math::Matrix<double, 3, 1> &a) { a.data[0][0] = (double)x; }
        static void setY(double y, math::Matrix<double, 3, 1> &a) { a.data[1][0] = (double)y; }
        static void setZ(double z, math::Matrix<double, 3, 1> &a) { a.data[2][0] = (double)z; }
        void setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &a);

    private:
        double _light_angle{33};
        math::Matrix<double, 3, 1> _u{{{{5.0}, {5.0}, {0}}}};
        math::Matrix<double, 3, 1> _v{{{{5.0}, {5.0}, {0}}}};
    };

} // namespace Raytracer::plugin
