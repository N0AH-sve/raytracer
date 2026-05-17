/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Model
*/

#include "Models.hpp"

namespace Raytracer::plugin {
    const std::string_view &Models::getParam() const {
        return param;
    }

    void Models::updateMatrixFromModels(TransformMatrix &currentMatrix, const std::string &name) {
        auto it = _modelMatrices.find(name);
        if (it != _modelMatrices.end()) {
            currentMatrix = it->second * currentMatrix;
        } else {
            _modelMatrices[name] = currentMatrix;
        }
    }

    bool Models::handleIfModel(data::LibData::Data<Raytracer::utils::RawValue> &data, TransformMatrix &currentMatrix) {
        if (data.name == param) {
            if (auto modelName = std::get_if<std::string>(&data.value)) {
                updateMatrixFromModels(currentMatrix, *modelName);
                return true;
            }
            return false;
        }
        return false;
    }
} // namespace Raytracer::plugin