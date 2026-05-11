/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SpaceData
*/

#pragma once
#include "math/Matrix.hpp"
#include "parsing/LibData.hpp"

namespace Raytracer::utils {
    class SpaceData {
    public:
        using SpaceDataFunc = std::function<void(const data::LibData::Data<RawValue> &, math::Matrix<double, 3, 1> &)>;

        static math::Matrix<double, 3, 1> getSpaceData(const data::LibData::Data<utils::RawValue> &data) {
            math::Matrix<double, 3, 1> result{{{{0.0}, {0.0}, {0.0}}}};

            for (const auto &spaceDataParam : data.parameters) {
                auto it = _spaceDataMap.find(spaceDataParam.name);

                if (it != _spaceDataMap.end())
                    it->second(spaceDataParam, result);
            }
            return result;
        }

        static inline const std::unordered_map<std::string, SpaceDataFunc> _spaceDataMap = {
            {"x",
             [](const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &spaceData) {
                 spaceData.data[0][0] = std::get<double>(data.value);
             }},
            {"y",
             [](const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &spaceData) {
                 spaceData.data[1][0] = std::get<double>(data.value);
             }},
            {"z", [](const data::LibData::Data<utils::RawValue> &data, math::Matrix<double, 3, 1> &spaceData) {
                 spaceData.data[2][0] = std::get<double>(data.value);
             }}};

    private:
    };
} // namespace Raytracer::utils