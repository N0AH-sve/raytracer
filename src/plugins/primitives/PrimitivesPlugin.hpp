/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#pragma once

#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {
    class PrimitivesPlugin : public IPlugin {
    public:
        PrimitivesPlugin() = default;
        ~PrimitivesPlugin() = default;
        void create(data::LibData &_libData) override;

    protected:
    private:
        
    };
}