/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** RawValue
*/

#pragma once
#include <variant>
#include <string>

namespace Raytracer::utils {
    using RawValue = std::variant<std::monostate, int, double, std::string>;
}