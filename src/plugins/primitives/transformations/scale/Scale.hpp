/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Scale
*/

#pragma once
#include "ATransformation.hpp"

namespace Raytracer::plugin {

    class Scale : public ATransformation {
    public:
        Scale() = default;
        Scale(float scaleX, float scaleY, float scaleZ);
        ~Scale() noexcept override = default;

        void setScale(float scaleX, float scaleY, float scaleZ);
        std::array<float, 3> getScale() const;

    private:
        std::array<float, 3> _scale{1, 1, 1};
    };

} // namespace Raytracer::plugin