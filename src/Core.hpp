/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once
#include <memory>
#include <string>
#include <vector>
#include <map>
#include "IObject.hpp"
#include "LibData.hpp"
#include "plugins/IPlugin.hpp"
#include "loader/DLLoader.hpp"

namespace Raytracer {
    class Core {
        public:
            Core(int ac, const char **av);
            ~Core() = default;

            struct Plugin {
                std::vector<std::unique_ptr<IObject>> object;
                std::unique_ptr<plugin::IPlugin> plugin;
                data::LibData libData;
            };
            int run();
        protected:
        private:
            bool handleArgs();
            void openingPlugins();
            void getObjectsFromPlugins();
            void getLibDataFromPlugins();
            std::string _arg;
            std::vector<std::unique_ptr<DLLoader<plugin::IPlugin>>> _loaders;
            std::map<std::string, Plugin> _plugins;
    };
}