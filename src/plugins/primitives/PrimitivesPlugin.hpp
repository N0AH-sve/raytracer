/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#pragma once

#include "plugins/IPlugin.hpp"
#include "plugins/Plugins.hpp"
#include <vector>

namespace Raytracer::plugin {
    class PrimitivesPlugin : public IPlugin {
    public:
        PrimitivesPlugin() = default;
        ~PrimitivesPlugin() = default;
        std::vector<std::unique_ptr<Raytracer::IObject>> create(data::LibData &_libData) override;

    private:
        Plugins _plugin{"./plugins/shapes"};
    };
} // namespace Raytracer::plugin