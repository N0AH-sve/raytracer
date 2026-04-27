/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** CameraPlugin
*/

#pragma once
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {
    class CameraPlugin : public IPlugin {
    public:
        CameraPlugin() = default;
        ~CameraPlugin() = default;
        std::vector<std::unique_ptr<Raytracer::IObject>> create(data::LibData &_libData) override;

    protected:
    private:
    };
} // namespace Raytracer::plugin