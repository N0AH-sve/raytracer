/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Scale
*/

#include "Scale.hpp"

namespace Raytracer::plugin {
    Scale::Scale(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
        setScale(_scale[0], _scale[1], _scale[2]);
    }

    void Scale::setScale(float scaleX, float scaleY, float scaleZ) {
        _scale = {scaleX, scaleY, scaleZ};
        TransformMatrix scaleMatrix = TransformMatrix::identity();
        scaleMatrix.at(0, 0) = scaleX;
        scaleMatrix.at(1, 1) = scaleY;
        scaleMatrix.at(2, 2) = scaleZ;
        setMatrix(scaleMatrix);
    }

    std::array<float, 3> Scale::getScale() const {
        return _scale;
    }
} // namespace Raytracer::plugin