/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once
#include "Camera.hpp"
#include "IObject.hpp"
#include "LibData.hpp"
#include "loader/DLLoader.hpp"
#include "plugins/IPlugin.hpp"
#include <map>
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
        void getLibDataFromPlugins();
        void setupCamera();
        void setupRenderer();
        Camera::ObjectList getSceneObjects() const;
        Camera::LightList getLights() const;

        std::string _arg;
        std::vector<std::unique_ptr<DLLoader<plugin::IPlugin>>> _loaders;
        std::unique_ptr<Camera> _camera;
        std::unique_ptr<plugin::Plugins> _plugins;
        std::vector<data::LibData> _libDataList;
    };
} // namespace Raytracer