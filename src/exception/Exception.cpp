/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Exception
*/

#include "Exception.hpp"

namespace Raytracer::exception {
    Exception::Exception(std::string_view message) : _message(message) {}

    const char *Exception::what() const noexcept {
        return _message.c_str();
    }
} // namespace Raytracer::exception