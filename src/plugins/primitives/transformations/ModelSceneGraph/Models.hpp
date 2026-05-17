/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Model
*/

#pragma once
#include "math/Matrix.hpp"
#include "parsing/LibData.hpp"
#include <map>
#include <string>

namespace Raytracer::plugin {
    class Models {
    public:
        using TransformMatrix = math::Mat4d;
        constexpr static const std::string_view param = "model";

        Models() = default;

        const std::string_view &getParam() const;
        void updateMatrixFromModels(TransformMatrix &currentMatrix, const std::string &name);
        bool handleIfModel(data::LibData::Data<Raytracer::utils::RawValue> &data, TransformMatrix &currentMatrix);

    private:
        std::map<std::string, TransformMatrix> _modelMatrices;
    };
} // namespace Raytracer::plugin