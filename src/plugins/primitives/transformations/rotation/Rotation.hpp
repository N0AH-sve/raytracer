/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Rotation
*/

#pragma once
#include "ATransformationPlugin.hpp"
#include "utils/FuncObject.hpp"

namespace Raytracer::plugin {

    class Rotation : public ATransformationPlugin<Rotation> {
    public:
        Rotation() = default;
        Rotation(float angleX, float angleY, float angleZ);
        ~Rotation() noexcept override = default;

        void setRotation(float angleX, float angleY, float angleZ);
        std::array<float, 3> getRotation() const;

    private:
        std::array<float, 3> _rotation{0, 0, 0};
    };

} // namespace Raytracer::plugin