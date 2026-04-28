/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** InvalidFile
*/

#pragma once
#include "Exception.hpp"

namespace Raytracer::exception {
    class InvalidFile : public Exception {
    public:
        using Exception::Exception;
    };
} // namespace Raytracer::exception
