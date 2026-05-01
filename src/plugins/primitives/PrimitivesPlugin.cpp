/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"
#include "IObject.hpp"
#include "LibData.hpp"
#include <memory>

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<IObject>> PrimitivesPlugin::create(data::LibData &_libData) {
        std::vector<std::unique_ptr<IObject>> objects;
        for (auto &param : _libData.data().parameters) {
            data::LibData libData(param);
            _plugin.createObjectsFromLibData(libData);
            objects.insert(objects.end(), std::make_move_iterator(_plugin.objects().back().begin()),
                           std::make_move_iterator(_plugin.objects().back().end()));
        }

        return objects;
    }
} // namespace Raytracer::plugin
