/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AScatterer
*/

#pragma once
#include "IMaterial.hpp"

namespace Raytracer::plugin {
    class AScatterer : public IMaterial {
    public:
        AScatterer() = default;
        virtual ~AScatterer() = default;
    };
} // namespace Raytracer::plugin
