/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FuncObject
*/

#pragma once

#include "LibData.hpp"
#include <functional>

namespace Raytracer::utils {
    using FuncObject = std::function<void(const data::LibData::Data<RawValue> &)>;
} // namespace Raytracer::utils