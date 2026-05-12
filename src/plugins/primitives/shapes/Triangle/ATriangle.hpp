#pragma once

#include "math/Matrix.hpp"
#include "plugins/primitives/shapes/AShape.hpp"

namespace Raytracer::plugin {
    class ATriangle : virtual public IShape {
    public:
        ATriangle() = default;
        [[nodiscard]] bool hit(const math::Ray3d &ray, double tMin, double tMax,
                               HitRecord &rec) const override;
        [[nodiscard]] std::optional<AABB> boundingBox() const override;

    protected:
        math::Matrix<double, 3, 1> _Apoint{};
        math::Matrix<double, 3, 1> _Bpoint{};
        math::Matrix<double, 3, 1> _Cpoint{};
    };
} // namespace Raytracer::plugin