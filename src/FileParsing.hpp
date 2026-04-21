/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FileParsing
*/

#pragma once

#include "LibData.hpp"
#include <vector>
#include <filesystem>
#include <libconfig.h++>

namespace Raytracer::data {
    class FileParsing {
    public:
        FileParsing(const std::string &filePath);
        ~FileParsing() = default;

        std::vector<LibData> parseFile();
    protected:
    private:
        std::filesystem::path _filePath;
        libconfig::Config _file;
        std::vector<LibData> _libData;
    };
}