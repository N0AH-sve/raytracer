/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MatrixTransformation
*/

#include "MatrixTransformation.hpp"
#include <variant>

namespace Raytracer::plugin {

    MatrixTransformation::MatrixTransformation(data::LibData::Data<utils::RawValue> &data) {
        auto *targetData = &data;
        if (data.parameters.size() == 1 && data.parameters[0].name == "matrix") {
            targetData = &data.parameters[0];
        }
        if (targetData->parameters.size() != 16) {
            throw std::invalid_argument("MatrixTransformation: Expected an array of exactly 16 values, got " +
                                        std::to_string(targetData->parameters.size()));
        }
        TransformMatrix mat;

        for (size_t r = 0; r < 4; ++r) {
            for (size_t c = 0; c < 4; ++c) {
                size_t index = r * 4 + c;
                auto &element = targetData->parameters[index];

                if (std::holds_alternative<double>(element.value)) {
                    mat.data[r][c] = static_cast<float>(std::get<double>(element.value));
                } else if (std::holds_alternative<int>(element.value)) {
                    mat.data[r][c] = static_cast<float>(std::get<int>(element.value));
                } else {
                    throw std::invalid_argument("MatrixTransformation: Matrix element at index " +
                                                std::to_string(index) + " is not a valid number.");
                }
            }
        }
        setMatrix(mat);
    }
    MatrixTransformation::MatrixTransformation(const std::vector<float> &values) {
        if (values.size() != 16)
            throw std::invalid_argument("MatrixTransformation: matrix must have 16 values");
        TransformMatrix mat;
        for (size_t r = 0; r < 4; ++r)
            for (size_t c = 0; c < 4; ++c)
                mat.data[r][c] = values[r * 4 + c];
        setMatrix(mat);
    }

    MatrixTransformation::MatrixTransformation(const std::vector<const ATransformation *> &transforms) {
        TransformMatrix mat = TransformMatrix::identity();
        for (const auto *t : transforms) {
            mat = t->getMatrix() * mat;
        }
        setMatrix(mat);
    }
} // namespace Raytracer::plugin