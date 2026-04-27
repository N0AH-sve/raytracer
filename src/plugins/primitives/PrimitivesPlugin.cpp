/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<Raytracer::IObject>> PrimitivesPlugin::create(data::LibData &_libData) {
        auto data = _libData.data();
        std::vector<std::unique_ptr<Raytracer::IObject>> primitives;
        for (auto &param : data.parameters) {
            for (auto &primitiveData : param.parameters) {
                auto primitive = _factory.create(param.name, primitiveData);
                if (primitive) {
                    primitives.push_back(std::move(primitive));
                }
            }
        }
        return primitives;
    }
} // namespace Raytracer::plugin
