/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Translation
*/

#pragma once
#include "ATransformationPlugin.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
class Translation : public ATransformationPlugin<Translation> {
public:
    Translation() = default;
    Translation(data::LibData::Data<utils::RawValue> &data);
    ~Translation() noexcept override = default;
    void setTranslation(float x, float y, float z);
    std::array<float, 3> getTranslation() const;
private:
    std::map<std::string, utils::FuncObject> _setters = {
        {"x", [this](const data::LibData::Data<utils::RawValue> &data) {
            if (std::holds_alternative<double>(data.value))
                _translation[0] = std::get<double>(data.value);
        }},
        {"y", [this](const data::LibData::Data<utils::RawValue> &data) {
            if (std::holds_alternative<double>(data.value))
                _translation[1] = std::get<double>(data.value);
        }},
        {"z", [this](const data::LibData::Data<utils::RawValue> &data) {
            if (std::holds_alternative<double>(data.value))
                _translation[2] = std::get<double>(data.value);
        }}
    };
    std::array<float, 3> _translation{0, 0, 0};
};
} // namespace Raytracer::plugin