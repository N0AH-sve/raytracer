/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ITransformation
*/

#pragma once
#include "math/Matrix.hpp"
#include "IObject.hpp"

namespace Raytracer::plugin {

    using TransformMatrix = Raytracer::math::Mat4f;

    class ITransformation : public Raytracer::IObject {
    public:
        ITransformation() = default;
        virtual ~ITransformation() noexcept = default;

        virtual const TransformMatrix &getMatrix() const = 0;
        virtual void setMatrix(const TransformMatrix &matrix) = 0;
        virtual void compose(const TransformMatrix &other) = 0;
        virtual void reset() = 0;
    };

} // namespace Raytracer::plugin
