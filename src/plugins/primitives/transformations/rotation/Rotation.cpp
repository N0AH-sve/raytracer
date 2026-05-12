/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Rotation
*/

#include "Rotation.hpp"
#include <cmath>
#include <numbers>

namespace Raytracer::plugin {
    Rotation::Rotation(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
        setRotation(_rotation[0], _rotation[1], _rotation[2]);
    }

    void Rotation::setRotation(float angleX, float angleY, float angleZ) {
        _rotation = {angleX, angleY, angleZ};
        TransformMatrix rotationMatrix = TransformMatrix::identity();

        float radX = angleX * static_cast<float>(std::numbers::pi) / 180.0f;
        float radY = angleY * static_cast<float>(std::numbers::pi) / 180.0f;
        float radZ = angleZ * static_cast<float>(std::numbers::pi) / 180.0f;

        TransformMatrix rotX = TransformMatrix::identity();
        rotX.data[1][1] = std::cos(radX);
        rotX.data[1][2] = -std::sin(radX);
        rotX.data[2][1] = std::sin(radX);
        rotX.data[2][2] = std::cos(radX);

        TransformMatrix rotY = TransformMatrix::identity();
        rotY.data[0][0] = std::cos(radY);
        rotY.data[0][2] = std::sin(radY);
        rotY.data[2][0] = -std::sin(radY);
        rotY.data[2][2] = std::cos(radY);

        TransformMatrix rotZ = TransformMatrix::identity();
        rotZ.data[0][0] = std::cos(radZ);
        rotZ.data[0][1] = -std::sin(radZ);
        rotZ.data[1][0] = std::sin(radZ);
        rotZ.data[1][1] = std::cos(radZ);

        rotationMatrix = rotZ * rotY * rotX;
        setMatrix(rotationMatrix);
    }

    std::array<float, 3> Rotation::getRotation() const {
        return _rotation;
    }
} // namespace Raytracer::plugin