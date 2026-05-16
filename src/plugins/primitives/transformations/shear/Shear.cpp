/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Shear
*/

#include "Shear.hpp"

namespace Raytracer::plugin {
    Shear::Shear(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
        setShear(_shear[0], _shear[1], _shear[2], _shear[3], _shear[4], _shear[5]);
    }

    void Shear::setShear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY) {
        _shear = {shearXY, shearXZ, shearYX, shearYZ, shearZX, shearZY};
        TransformMatrix shearMatrix = TransformMatrix::identity();
        shearMatrix.at(0, 1) = shearXY;
        shearMatrix.at(0, 2) = shearXZ;
        shearMatrix.at(1, 0) = shearYX;
        shearMatrix.at(1, 2) = shearYZ;
        shearMatrix.at(2, 0) = shearZX;
        shearMatrix.at(2, 1) = shearZY;
        setMatrix(shearMatrix);
    }

    std::array<float, 6> Shear::getShear() const {
        return _shear;
    }
} // namespace Raytracer::plugin