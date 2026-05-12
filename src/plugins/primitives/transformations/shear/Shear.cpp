/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Shear
*/

#include "Shear.hpp"

namespace Raytracer::plugin {
    Shear::Shear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY) {
        setShear(shearXY, shearXZ, shearYX, shearYZ, shearZX, shearZY);
    }

    void Shear::setShear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY) {
        _shear = {shearXY, shearXZ, shearYX, shearYZ, shearZX, shearZY};
        TransformMatrix shearMatrix = TransformMatrix::identity();
        shearMatrix.data[0][1] = shearXY;
        shearMatrix.data[0][2] = shearXZ;
        shearMatrix.data[1][0] = shearYX;
        shearMatrix.data[1][2] = shearYZ;
        shearMatrix.data[2][0] = shearZX;
        shearMatrix.data[2][1] = shearZY;
        setMatrix(shearMatrix);
    }

    std::array<float, 6> Shear::getShear() const {
        return _shear;
    }
} // namespace Raytracer::plugin