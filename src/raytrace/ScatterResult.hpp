/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ScatterResult
*/

#pragma once
#include "math/Ray.hpp"
#include "utils/Color.hpp"

namespace Raytracer {
    struct ScatterResult {
        math::Ray3d scattered{};
        Color attenuation{0, 0, 0};
        Color emitted{0, 0, 0};
        bool didScatter{false};
    };
} // namespace Raytracer
