/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Shear
*/

#pragma once
#include "ATransformationPlugin.hpp"
#include "utils/FuncObject.hpp"

namespace Raytracer::plugin {

    class Shear : public ATransformationPlugin<Shear> {
    public:
        Shear() = default;
        Shear(data::LibData::Data<utils::RawValue> &data);
        ~Shear() noexcept override = default;

        void setShear(float shearXY, float shearXZ, float shearYX, float shearYZ, float shearZX, float shearZY);
        std::array<float, 6> getShear() const;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"xy",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[0] = std::get<double>(data.value);
             }},
            {"xz",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[1] = std::get<double>(data.value);
             }},
            {"yx",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[2] = std::get<double>(data.value);
             }},
            {"yz",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[3] = std::get<double>(data.value);
             }},
            {"zx",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[4] = std::get<double>(data.value);
             }},
            {"zy", [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<double>(data.value))
                     _shear[5] = std::get<double>(data.value);
             }}};
        std::array<float, 6> _shear{0, 0, 0, 0, 0, 0};
    };

} // namespace Raytracer::plugin