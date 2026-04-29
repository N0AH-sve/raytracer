/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FailedRender
*/

#pragma once
#include "Exception.hpp"

namespace Raytracer::exception {
    class FailedRender : public Exception {
    public:
        using Exception::Exception;
    };
} // namespace Raytracer::exception