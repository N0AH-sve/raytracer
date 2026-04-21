/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#pragma once
#include <string>
#include <vector>
#include "LibData.hpp"

namespace Raytracer {
    class Core {
        public:
            Core(int ac, char **av);
            ~Core() = default;

            int run();
        protected:
        private:
            bool handleArgs();
            std::string _arg;
            std::vector<data::LibData> _libData;
    };
}