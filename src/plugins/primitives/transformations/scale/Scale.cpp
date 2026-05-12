/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Scale
*/

#include "Scale.hpp"

namespace Raytracer::plugin {
    Scale::Scale(float scaleX, float scaleY, float scaleZ) {
        setScale(scaleX, scaleY, scaleZ);
    }

    void Scale::setScale(float scaleX, float scaleY, float scaleZ) {
        _scale = {scaleX, scaleY, scaleZ};
        TransformMatrix scaleMatrix = TransformMatrix::identity();
        scaleMatrix.data[0][0] = scaleX;
        scaleMatrix.data[1][1] = scaleY;
        scaleMatrix.data[2][2] = scaleZ;
        setMatrix(scaleMatrix);
    }

    std::array<float, 3> Scale::getScale() const {
        return _scale;
    }
} // namespace Raytracer::plugin
