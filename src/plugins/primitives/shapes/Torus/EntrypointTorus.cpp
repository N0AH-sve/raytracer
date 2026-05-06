//
// Created by noah on 04/05/2026.
//

#include "Torus.hpp"
#include "plugins/IPlugin.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Torus();
}
}