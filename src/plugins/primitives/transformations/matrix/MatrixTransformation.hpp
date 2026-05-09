/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MatrixTransformation
*/

#pragma once
#include "../ATransformation.hpp"
#include <stdexcept>
#include <vector>

namespace Raytracer::plugin {

    class MatrixTransformation : public ATransformation {
    public:
        MatrixTransformation() = default;
        ~MatrixTransformation() noexcept override = default;

        MatrixTransformation(const std::vector<float> &values);
        MatrixTransformation(const std::vector<const ATransformation *> &transforms);
    };

} // namespace Raytracer::plugin
