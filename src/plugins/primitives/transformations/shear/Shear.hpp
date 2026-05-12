/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Shear
*/

#pragma once
#include "ATransformation.hpp"

namespace Raytracer::plugin {

    class Shear : public ATransformation {
    public:
        Shear() = default;
        Shear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY);
        ~Shear() noexcept override = default;

        void setShear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY);
        std::array<float, 6> getShear() const;

    private:
        std::array<float, 6> _shear{0, 0, 0, 0, 0, 0};
    };

} // namespace Raytracer::plugin