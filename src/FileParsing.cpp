/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FileParsing
*/

#include "FileParsing.hpp"
#include <libconfig.h++>

namespace Raytracer::data {
    FileParsing::FileParsing(const std::string &filePath) : _filePath(filePath) {
        _file.readFile(_filePath.c_str());
    }

    std::vector<LibData> FileParsing::parseFile() {
        const libconfig::Setting &root = _file.getRoot();

        for (int i = 0; i < root.getLength(); ++i) {
            LibData libData;
            libData.setData(libData.parseData(root[i]));
            _libData.push_back(libData);
        }
        return _libData;
    }
} // namespace Raytracer::data