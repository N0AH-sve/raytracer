/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"

namespace Raytracer::plugin {
    void PrimitivesPlugin::create(data::LibData &_libData){

    }
}

extern "C" {
    Raytracer::plugin::IPlugin *myEntryPoint() {
        return new Raytracer::plugin::PrimitivesPlugin();
    }
}