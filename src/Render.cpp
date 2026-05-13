/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Render
*/

#include "Render.hpp"
#include "utils/Color.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace Raytracer {
    bool Render::createPPM(const std::vector<Color> &pixels, std::size_t width, std::size_t height) const {
        std::filesystem::path outputPath = "render.ppm";
        std::ofstream outputFile(outputPath);

        if (!outputFile.is_open()) {
            std::cerr << "Failed to create output file: " << outputPath << std::endl;
            return false;
        }

        outputFile << "P3\n";
        outputFile << width << " " << height << "\n";
        outputFile << "255\n";

        for (const auto &color : pixels) {
            outputFile << static_cast<int>(color.r()) << " " << static_cast<int>(color.g()) << " "
                       << static_cast<int>(color.b()) << "\n";
        }

        outputFile.close();
        std::cout << "PPM image created successfully at: " << outputPath << std::endl;
        return true;
    }
} // namespace Raytracer