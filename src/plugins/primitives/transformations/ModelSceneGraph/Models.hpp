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

        const std::string_view &getParam() const { return param; }
        void updateMatrixFromModels(TransformMatrix &currentMatrix, const std::string name) {
            auto it = _modelMatrices.find(name);
            if (it != _modelMatrices.end()) {
                currentMatrix = it->second * currentMatrix;
            } else {
                _modelMatrices[name] = currentMatrix;
            }
        }
        bool handleIfModel(data::LibData::Data<Raytracer::utils::RawValue> &data, TransformMatrix &currentMatrix) {
            if (data.name == param) {
                if (auto modelName = std::get_if<std::string>(&data.value)) {
                    updateMatrixFromModels(currentMatrix, *modelName);
                    return true;
                }
                return false;
            }
            return false;
        }

    private:
        std::map<std::string, TransformMatrix> _modelMatrices;
    };
} // namespace Raytracer::plugin