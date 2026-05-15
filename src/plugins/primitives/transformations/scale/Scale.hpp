/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Scale
*/

#pragma once
#include "ATransformationPlugin.hpp"
#include "utils/FuncObject.hpp"

namespace Raytracer::plugin {

    class Scale : public ATransformationPlugin<Scale> {
    public:
        Scale() = default;
        Scale(data::LibData::Data<utils::RawValue> &data);
        ~Scale() noexcept override = default;

        void setScale(float scaleX, float scaleY, float scaleZ);
        std::array<float, 3> getScale() const;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"x",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _scale[0] = std::get<double>(data.value);
             }},
            {"y",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _scale[1] = std::get<double>(data.value);
             }},
            {"z", [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _scale[2] = std::get<double>(data.value);
             }}};
        std::array<float, 3> _scale{1, 1, 1};
    };

} // namespace Raytracer::plugin