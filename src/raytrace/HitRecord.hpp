/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** HitRecord
*/

#pragma once
#include "math/Matrix.hpp"

namespace Raytracer {
    struct HitRecord {
        double t{0.0};
        math::Vec3d point{};
        math::Vec3d normal{};
        bool frontFace{false};
    };
} // namespace Raytracer
