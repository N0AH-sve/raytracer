/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IMaterial
*/

#pragma once
#include "IObject.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {
    class IMaterial : public IObject {
    public:
        IMaterial() = default;
        virtual ~IMaterial() = default;

        virtual Color color() const = 0;
    };
} // namespace Raytracer::plugin