//
// Created by noah on 11/05/2026.
//

//
// Created by noah on 07/05/2026.
//

#include "OBJShape.hpp"
#include "plugins/IPlugin.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::OBJShape();
}
}