/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ATransformation
*/

#pragma once
#include "ITransformation.hpp"
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {

    class ATransformation : public IPlugin, public ITransformation {
    public:
        ATransformation() = default;
        ~ATransformation() noexcept override = default;

        const TransformMatrix &getMatrix() const override { return _matrix; }
        void setMatrix(const TransformMatrix &matrix) override { _matrix = matrix; }
        void compose(const TransformMatrix &other) override { _matrix = other * _matrix; }
        void reset() override { _matrix = TransformMatrix::identity(); }

    private:
        TransformMatrix _matrix{TransformMatrix::identity()};
    };

} // namespace Raytracer::plugin