/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Render
*/

#pragma once

#include "exception/FailedRender.hpp"
#include "utils/Color.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace Raytracer {
    class Render {
    public:
        Render() = default;
        ~Render() = default;

        bool createPPM(const std::vector<Color> &pixels, std::size_t width, std::size_t height) const;
    };
} // namespace Raytracer