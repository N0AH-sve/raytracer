/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#pragma once

#include "PrimitivesFactory.hpp"
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {
    class PrimitivesPlugin : public IPlugin {
    public:
        PrimitivesPlugin() = default;
        ~PrimitivesPlugin() = default;
        std::vector<std::unique_ptr<Raytracer::IObject>> create(data::LibData &_libData) override;

    protected:
    private:
        PrimitivesFactory _factory;
    };
} // namespace Raytracer::plugin