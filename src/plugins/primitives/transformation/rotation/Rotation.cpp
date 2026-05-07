/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Rotation
*/

#include "Rotation.hpp"

namespace Raytracer::plugin {
    Rotation::Rotation(float angleX, float angleY, float angleZ) {
        setRotation(angleX, angleY, angleZ);
    }

    void Rotation::setRotation(float angleX, float angleY, float angleZ) {
        _rotation = {angleX, angleY, angleZ};
        TransformMatrix rotationMatrix = TransformMatrix::identity();

        float radX = angleX * static_cast<float>(M_PI) / 180.0f;
        float radY = angleY * static_cast<float>(M_PI) / 180.0f;
        float radZ = angleZ * static_cast<float>(M_PI) / 180.0f;

        TransformMatrix rotX = TransformMatrix::identity();
        rotX.data[1][1] = cos(radX);
        rotX.data[1][2] = -sin(radX);
        rotX.data[2][1] = sin(radX);
        rotX.data[2][2] = cos(radX);

        TransformMatrix rotY = TransformMatrix::identity();
        rotY.data[0][0] = cos(radY);
        rotY.data[0][2] = sin(radY);
        rotY.data[2][0] = -sin(radY);
        rotY.data[2][2] = cos(radY);

        TransformMatrix rotZ = TransformMatrix::identity();
        rotZ.data[0][0] = cos(radZ);
        rotZ.data[0][1] = -sin(radZ);
        rotZ.data[1][0] = sin(radZ);
        rotZ.data[1][1] = cos(radZ);

        rotationMatrix = rotZ * rotY * rotX;
        setMatrix(rotationMatrix);
    }

    std::array<float, 3> Rotation::getRotation() const {
        return _rotation;
    }
} // namespace Raytracer::plugin