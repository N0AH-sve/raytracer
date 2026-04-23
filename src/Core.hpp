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
#include "LibData.hpp"
#include "plugins/IPlugin.hpp"
#include "loader/DLLoader.hpp"

namespace Raytracer {
    class Core {
        public:
            Core(int ac, char **av);
            ~Core() = default;

            int run();
        protected:
        private:
            bool handleArgs();
            void openingPlugins();
            std::string _arg;
            std::vector<data::LibData> _libData;
            std::vector<std::unique_ptr<DLLoader<plugin::IPlugin>>> _loaders;
            std::map<std::string, std::unique_ptr<plugin::IPlugin>> _plugins;
    };
}