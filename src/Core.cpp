/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include <iostream>
#include "exception/InvalidArgument.hpp"
#include <filesystem>
#include "FileParsing.hpp"

namespace Raytracer {
    Core::Core(int ac, char **av) {
        if (ac == 2) {
            _arg = std::string(av[1]);
        }
    }

    int Core::run() {
        try {
            if (!handleArgs()) {
                return 0;
            }
            _libData = data::FileParsing(_arg).parseFile();
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 84;
        }
        return 0;
    }

    bool Core::handleArgs() {
        std::string helpMsg = "USAGE: ./raytracer <SCENE_FILE>\n\tSCENE_FILE: scene configuration";

        if (_arg.empty()) {
            throw exception::InvalidArgument(helpMsg);
        } else if (_arg == "--help") {
            std::cout << helpMsg << std::endl;
            return false;
        } else if (!std::filesystem::exists(_arg)) {
            throw exception::InvalidArgument("File does not exist: " + _arg);
        }
        return true;
    }
}