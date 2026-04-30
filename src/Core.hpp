/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once

#include "plugins/Plugins.hpp"
#include <string>

namespace Raytracer {
    class Core {
    public:
        Core(int ac, const char **av);
        ~Core() = default;

        int run();

    protected:
    private:
        bool handleArgs();
        void getLibDataFromPlugins();
        std::string _arg;
        std::unique_ptr<plugin::Plugins> _plugins;
    };
} // namespace Raytracer