/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** HitRecord
*/

#pragma once
#include "math/Matrix.hpp"

namespace Raytracer::plugin {
    class SceneObject;
}

namespace Raytracer {
    struct HitRecord {
        double t{0.0};
        math::Vec3d point{};
        math::Vec3d normal{};
        double u{0.0};
        double v{0.0};
        bool frontFace{false};
        plugin::SceneObject *object{nullptr};

        [[nodiscard]] math::Matrix<double, 4, 1> origin() const {
            return math::makePoint<double, 3>({point.data[0][0], point.data[1][0], point.data[2][0]});
        }
    };
} // namespace Raytracer
