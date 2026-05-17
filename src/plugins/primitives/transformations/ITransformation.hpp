/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ITransformation
*/

#pragma once
#include "IObject.hpp"
#include "ModelSceneGraph/Models.hpp"
#include "math/Matrix.hpp"

namespace Raytracer::plugin {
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
