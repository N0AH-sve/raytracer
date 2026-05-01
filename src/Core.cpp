/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include "FileParsing.hpp"
#include "exception/InvalidArgument.hpp"
#include <filesystem>
#include <iostream>
#include <string>

namespace Raytracer {
    Core::Core(int ac, const char **av) {
        if (ac == 2) {
            _arg = std::string(av[1]);
        }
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

    void Core::getObjectsFromData() {
        for (auto &[name, pluginObj] : _plugins) {
            if (pluginObj.plugin) {
                auto objects = pluginObj.plugin->create(pluginObj.libData);
                pluginObj.object = std::move(objects);
            }
        }
    }

    void Core::setupCamera() {
        plugin::OriginPOV *origin = nullptr;
        plugin::Screen *screen = nullptr;

        for (auto &[name, pluginObj] : _plugins) {
            for (const auto &obj : pluginObj.object) {
                if (auto cam = dynamic_cast<plugin::OriginPOV *>(obj.get())) {
                    origin = cam;
                } else if (auto scr = dynamic_cast<plugin::Screen *>(obj.get())) {
                    screen = scr;
                }
            }
        }

        if (!origin || !screen) {
            throw exception::InvalidArgument("Camera setup failed: missing OriginPOV or Screen");
        }

        _camera = std::make_unique<Camera>(*origin, *screen);
    }

    void Core::getLibDataFromPlugins() {
        auto fileParser = data::FileParsing(_arg);
        auto libDataList = fileParser.parseFile();

        for (auto &libData : libDataList) {
            _plugins->createObjectsFromLibData(libData);
        }
    }

    int Core::run() {
        try {
            if (!handleArgs()) {
                return 0;
            }
            _plugins = std::make_unique<plugin::Plugins>("./plugins");
            getLibDataFromPlugins();
            getObjectsFromData();
            setupCamera();
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 84;
        }
        return 0;
    }
} // namespace Raytracer