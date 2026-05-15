/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Rotation
*/

#pragma once
#include "ATransformationPlugin.hpp"
#include "utils/FuncObject.hpp"

namespace Raytracer::plugin {

    class Rotation : public ATransformationPlugin<Rotation> {
    public:
        Rotation() = default;
        Rotation(data::LibData::Data<utils::RawValue> &data);
        ~Rotation() noexcept override = default;

        void setRotation(float angleX, float angleY, float angleZ);
        std::array<float, 3> getRotation() const;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"x",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _rotation[0] = std::get<double>(data.value);
             }},
            {"y",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _rotation[1] = std::get<double>(data.value);
             }},
            {"z", [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _rotation[2] = std::get<double>(data.value);
             }}};
        std::array<float, 3> _rotation{0, 0, 0};
    };

} // namespace Raytracer::plugin