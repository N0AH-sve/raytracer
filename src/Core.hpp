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

        std::string _arg;
    };
} // namespace Raytracer