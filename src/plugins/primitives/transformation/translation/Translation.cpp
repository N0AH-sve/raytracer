/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Translation
*/

#include "Translation.hpp"

namespace Raytracer::plugin {
    Translation::Translation(float x, float y, float z) {
        setTranslation(x, y, z);
    }

    void Translation::setTranslation(float x, float y, float z) {
        _translation = {x, y, z};
        TransformMatrix translationMatrix = TransformMatrix::identity();
        translationMatrix.data[0][3] = x;
        translationMatrix.data[1][3] = y;
        translationMatrix.data[2][3] = z;
        setMatrix(translationMatrix);
    }

    std::array<float, 3> Translation::getTranslation() const {
        return _translation;
    }
} // namespace Raytracer::plugin