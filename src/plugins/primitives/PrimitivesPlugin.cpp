/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"
#include "IObject.hpp"
#include "LibData.hpp"

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<IObject>> PrimitivesPlugin::create(data::LibData &_libData) {
        for (auto &param : _libData.data().parameters) {
            data::LibData libData(param);
            _plugin.createObjectsFromLibData(libData);
        }

        return std::move(_plugin.objects());
    }
} // namespace Raytracer::plugin
