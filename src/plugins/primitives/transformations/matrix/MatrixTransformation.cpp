/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MatrixTransformation
*/

#include "MatrixTransformation.hpp"

namespace Raytracer::plugin {

    MatrixTransformation::MatrixTransformation(data::LibData::Data<utils::RawValue> &data) {
        (void)data;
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