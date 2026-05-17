/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FuncObject
*/

#pragma once

#include "parsing/LibData.hpp"
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <variant>

namespace Raytracer::utils {
    using FuncObject = std::function<void(const data::LibData::Data<RawValue> &)>;

    inline void applySetters(const data::LibData::Data<RawValue> &data, std::map<std::string, FuncObject> &setters) {
        for (const auto &param : data.parameters) {
            auto it = setters.find(param.name);
            if (it == setters.end())
                continue;
            try {
                it->second(param);
            } catch (const std::bad_variant_access &e) {
                throw std::runtime_error("invalid type for parameter '" + param.name + "': " + e.what());
            } catch (const std::exception &e) {
                throw std::runtime_error("invalid value for parameter '" + param.name + "': " + e.what());
            }
        }
    }
} // namespace Raytracer::utils
