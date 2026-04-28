#pragma once
#include "IObject.hpp"
#include "LibData.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

#include <vector>

namespace Raytracer::plugin {

    class ILight /*: public AObject */ { // en attente pr eliott
    public:
        virtual ~ILight() = default;

        virtual Color computeLight(const math::Matrix<float, 3, 1> &hit_point,
                                   const math::Matrix<float, 3, 1> &normal) const = 0;

    protected:
        math::Matrix<float, 3, 1> _light_direction;
        float _light_intensity{1.0};

    };
} // namespace Raytracer::plugin