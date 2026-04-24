/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** CameraPlugin
*/

#include "CameraPlugin.hpp"
#include "Camera.hpp"
#include "LibData.hpp"
#include <memory>

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<Raytracer::IObject>> CameraPlugin::create(data::LibData &_libData) {
        std::vector<std::unique_ptr<Raytracer::IObject>> cameras;
        cameras.push_back(std::make_unique<Camera>(_libData));
        return cameras;
    }
}
