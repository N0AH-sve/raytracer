#pragma once

#include "math/Matrix.hpp"
#include "plugins/primitives/shapes/IShape.hpp"

namespace Raytracer::plugin {
    class ATriangle : public IShape {
    public:
        ATriangle() = default;
        virtual ~ATriangle() noexcept = default;
        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        virtual void bakeTransformation(const TransformMatrix &matrix) override = 0;

    protected:
        math::Matrix<double, 3, 1> _Apoint{};
        math::Matrix<double, 3, 1> _Bpoint{};
        math::Matrix<double, 3, 1> _Cpoint{};
    };
} // namespace Raytracer::plugin