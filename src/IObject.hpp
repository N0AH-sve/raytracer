/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IObject
*/

#pragma once
#include "math/Matrix.hpp"

namespace Raytracer {
    class IObject {
    public:
        virtual ~IObject() = default;

        using TransformMatrix = math::Mat4d;
    protected:
    private:
    };
} // namespace Raytracer