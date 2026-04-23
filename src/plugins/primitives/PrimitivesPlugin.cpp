/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<Raytracer::IObject>> PrimitivesPlugin::create(data::LibData &_libData){
        auto data = _libData.data();
        std::vector<std::unique_ptr<Raytracer::IObject>> primitives;
        for (const auto &param : data.parameters) {
            if (_factory._creators.find(param.name) != _factory._creators.end()) {
                auto primitive = _factory._creators[param.name](_libData);
                primitives.push_back(std::move(primitive));
            }
        }
        return primitives;
    }
}

extern "C" {
    Raytracer::plugin::IPlugin *myEntryPoint() {
        return new Raytracer::plugin::PrimitivesPlugin();
    }
}