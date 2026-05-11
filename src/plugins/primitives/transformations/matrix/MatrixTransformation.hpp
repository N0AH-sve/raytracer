/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MatrixTransformation
*/

#pragma once
#include "../ATransformationPlugin.hpp"
#include <stdexcept>
#include <vector>

namespace Raytracer::plugin {

    class MatrixTransformation : public ATransformationPlugin<MatrixTransformation> {
    public:
        MatrixTransformation() = default;
        MatrixTransformation(data::LibData::Data<utils::RawValue> &data);
        ~MatrixTransformation() noexcept override = default;

        MatrixTransformation(const std::vector<float> &values);
        MatrixTransformation(const std::vector<const ATransformation *> &transforms);
    };

} // namespace Raytracer::plugin
