/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include "exception/InvalidArgument.hpp"
#include "utils/File.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include "display/SFML.hpp"

namespace Raytracer {
    Core::Core(int ac, const char **av) {
        for (int i = 1; i < ac; i++)
            _arg.emplace_back(av[i]);
        if (_arg.size() > 2)
            throw exception::InvalidArgument("Too many arguments provided");
    }

    bool Core::handleArgs() {
        std::string helpMsg = "USAGE: ./raytracer [-d] <SCENE_FILE>\n\t-d: display mode with SFML\n\tSCENE_FILE: scene configuration";

        if (_arg.empty())
            throw exception::InvalidArgument(helpMsg);
        else if (_arg[0] == "--help") {
            std::cout << helpMsg << std::endl;
            return false;
        } else if (_arg[0] == "-d") {
            if (_arg.size() != 2)
                throw exception::InvalidArgument(helpMsg);
            _display = true;
            _sceneFile = _arg[1];
        } else {
            if (_arg.size() != 1)
                throw exception::InvalidArgument(helpMsg);
            _sceneFile = _arg[0];
        }

        if (!std::filesystem::exists(_sceneFile))
            throw exception::InvalidArgument("File does not exist: " + _sceneFile);
        return true;
    }

    void Core::renderFile() const {
        utils::File file(_sceneFile);

        if (!file.camera())
            throw exception::InvalidArgument("Camera setup failed.");
        file.camera()->render();
    }

    int Core::run() {
        try {
            if (!handleArgs())
                return 0;
            if (_display)
                display::SFML(_sceneFile).run();
            else
                renderFile();
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 84;
        }
        return 0;
    }
} // namespace Raytracer
