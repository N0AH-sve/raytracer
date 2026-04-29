#pragma once
#include "AObject.hpp"
#include "IObject.hpp"
#include "LibData.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

#include <vector>

namespace Raytracer::plugin {

    class ILight : public AObject {
    public:
        virtual ~ILight() = default;

        virtual bool castsShadows() const = 0;
        virtual Color computeLight(const math::Matrix<double, 3, 1> &hit_point,
                                   const math::Matrix<double, 3, 1> &normal,
                                   Color colorObj) const = 0;

    protected:
        double _light_intensity{1.0};
    };
} // namespace Raytracer::plugin