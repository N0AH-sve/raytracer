//
// Created by noah on 07/05/2026.
//

#include "Triangle.hpp"
#include "plugins/IPlugin.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Triangle();
}
}