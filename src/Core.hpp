/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once

#include <string>
#include <vector>

namespace Raytracer {
    class Core {
    public:
        Core(int ac, const char **av);
        ~Core() = default;

        int run();

    private:
        bool handleArgs();
        void renderFile() const;

        std::vector<std::string> _arg;
        std::string _sceneFile;
        bool _display{false};
    };
} // namespace Raytracer
