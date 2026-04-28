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
#include <string>
#include <vector>

namespace Raytracer {
    class Core {
    public:
        Core(int ac, const char **av);
        ~Core() = default;

        int run();

    private:
        struct Plugin {
            std::vector<std::unique_ptr<IObject>> object;
            std::unique_ptr<plugin::IPlugin> plugin;
            data::LibData libData;
        };

        bool handleArgs();
        void openingPlugins();
        void getObjectsFromData();
        void getLibDataFromPlugins();
        void setupCamera();
        std::string _arg;
        std::vector<std::unique_ptr<DLLoader<plugin::IPlugin>>> _loaders;
        std::map<std::string, Plugin> _plugins;
        std::unique_ptr<Camera> _camera;
    };
} // namespace Raytracer