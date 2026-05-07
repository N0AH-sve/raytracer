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
        Translation(float x, float y, float z);
        ~Translation() noexcept override = default;

        void setTranslation(float x, float y, float z);

        std::array<float, 3> getTranslation() const;

    private:
        std::array<float, 3> _translation{0, 0, 0};
    };

} // namespace Raytracer::plugin