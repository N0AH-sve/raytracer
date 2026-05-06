#pragma once
#include "../ALight.hpp"

namespace Raytracer::plugin {

    class SquareSpotLight : public ALight {
    public:
        SquareSpotLight(data::LibData::Data<utils::RawValue> &data);

        static void setX(double x, math::Matrix<double, 3, 1> &a) { a.data[0][0] = x; }
        static void setY(double y, math::Matrix<double, 3, 1> &a) { a.data[1][0] = y; }
        static void setZ(double z, math::Matrix<double, 3, 1> &a) { a.data[2][0] = z; }
        void setLine(const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &a);

        [[nodiscard]] LightSample sample(const math::Vec3d &point) const override;

    private:
        double _light_angle{33};
        math::Matrix<double, 3, 1> _u{{{{5.0}, {5.0}, {0}}}};
        math::Matrix<double, 3, 1> _v{{{{5.0}, {5.0}, {0}}}};
    };

} // namespace Raytracer::plugin
