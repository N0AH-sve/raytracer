/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPlugin
*/

#pragma once

#include "LibData.hpp"

namespace Raytracer::plugin {
    class IPlugin {
    public:
        virtual ~IPlugin() = default;

        virtual void create(data::LibData &_libData) = 0;

    protected:
    private:
    };
}