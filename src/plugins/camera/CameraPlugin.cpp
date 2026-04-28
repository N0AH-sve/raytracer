/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** CameraPlugin
*/

#include "CameraPlugin.hpp"
#include "LibData.hpp"
#include "OriginPOV.hpp"
#include "Screen.hpp"
#include <memory>

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<Raytracer::IObject>> CameraPlugin::create(data::LibData &_libData) {
        std::vector<std::unique_ptr<Raytracer::IObject>> cameras;
        for (const auto &data : _libData.data().parameters) {
            for (const auto &param : data.parameters) {
                if (param.name == "screen")
                    cameras.push_back(std::make_unique<Screen>(data));
                if (param.name == "origin")
                    cameras.push_back(std::make_unique<OriginPOV>(data));
            }
        }
        return cameras;
    }
} // namespace Raytracer::plugin
