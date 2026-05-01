/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SpaceData
*/

#pragma once
#include "LibData.hpp"
#include "math/Matrix.hpp"

namespace Raytracer::utils {
    class SpaceData {
    public:
        static math::Matrix<double, 3, 1> getSpaceData(const data::LibData::Data<utils::RawValue> &data) {
            math::Matrix<double, 3, 1> result{{{{0.0}, {0.0}, {0.0}}}};

            for (const auto &param : data.parameters) {
                if (param.name == "x")
                    result.data[0][0] = std::get<double>(param.value);
                else if (param.name == "y")
                    result.data[1][0] = std::get<double>(param.value);
                else if (param.name == "z")
                    result.data[2][0] = std::get<double>(param.value);
            }
            return result;
        }

    private:
    };
} // namespace Raytracer::utils