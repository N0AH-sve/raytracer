/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FuncObject
*/

#pragma once

#include "LibData.hpp"
#include <functional>
#include <map>
#include <string>

namespace Raytracer::utils {
    using FuncObject = std::function<void(const data::LibData::Data<RawValue> &)>;

    inline void applySetters(const data::LibData::Data<RawValue> &data,
                             std::map<std::string, FuncObject> &setters) {
        for (const auto &param : data.parameters) {
            auto it = setters.find(param.name);
            if (it != setters.end())
                it->second(param);
        }
    }
} // namespace Raytracer::utils