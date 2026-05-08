/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once
#include "Camera.hpp"
#include "parsing/LibData.hpp"
#include <memory>

#include "plugins/Plugins.hpp"
#include <string>

namespace Raytracer {
    class Core {
    public:
        Core(int ac, const char **av);
        ~Core() = default;

        int run();

    private:
        bool handleArgs();
        void setupCamera();
        void setupRenderer();
        Camera::ObjectList getSceneObjects() const;
        Camera::LightList getLights() const;

        std::string _arg;
        std::unique_ptr<Camera> _camera;
        std::unique_ptr<plugin::Plugins> _plugins;
        std::vector<data::LibData> _libDataList;
    };
} // namespace Raytracer