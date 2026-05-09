/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Translation
*/

#include "Translation.hpp"

namespace Raytracer::plugin {
    Translation::Translation(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
        setTranslation(_translation[0], _translation[1], _translation[2]);
    }

    void Translation::setTranslation(float x, float y, float z) {
        _translation = {x, y, z};
        TransformMatrix m = TransformMatrix::identity();
        m.data[0][3] = x;
        m.data[1][3] = y;
        m.data[2][3] = z;
        setMatrix(m);
    }

    std::array<float, 3> Translation::getTranslation() const {
        return _translation;
    }
} // namespace Raytracer::plugin