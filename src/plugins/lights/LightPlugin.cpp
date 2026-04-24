//
// Created by noah on 24/04/2026.
//

#include "LightPlugin.hpp"

namespace Raytracer::plugin {

    void LightPlugin::create(data::LibData &_libData) {}

} // namespace Raytracer::plugin

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::LightPlugin();
}
}
