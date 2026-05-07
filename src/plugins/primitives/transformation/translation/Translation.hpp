/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Translation
*/

#pragma once
#include "ATransformation.hpp"

namespace Raytracer::plugin {

    class Translation : public ATransformation {
    public:
        Translation() = default;
        Translation(float x, float y, float z) { setTranslation(x, y, z); }
        ~Translation() noexcept override = default;

        void setTranslation(float x, float y, float z) {
            _translation = {x, y, z};
            TransformMatrix translationMatrix = TransformMatrix::identity();
            translationMatrix.data[0][3] = x;
            translationMatrix.data[1][3] = y;
            translationMatrix.data[2][3] = z;
            setMatrix(translationMatrix);
        }

        std::array<float, 3> getTranslation() const { return _translation; }

    private:
        std::array<float, 3> _translation{0, 0, 0};
    };

} // namespace Raytracer::plugin