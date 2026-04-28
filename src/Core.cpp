/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include "FileParsing.hpp"
#include "exception/InvalidArgument.hpp"
#include "exception/InvalidLibrary.hpp"
#include "loader/DLLoader.hpp"
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

namespace Raytracer {
    Core::Core(int ac, const char **av) {
        if (ac == 2) {
            _arg = std::string(av[1]);
        }
    }

    void Core::openingPlugins() {
        std::string dirPath = "plugins";

        for (const auto &entry : std::filesystem::directory_iterator(dirPath)) {
            std::string path = entry.path().string();
            auto loader = std::make_unique<DLLoader<plugin::IPlugin>>(path);
            if (!loader->hasSymbol("myEntryPoint")) {
                throw exception::InvalidLibrary("Symbol 'myEntryPoint' not found in: " + path);
            }
            auto plugin = std::unique_ptr<plugin::IPlugin>(loader->getInstance("myEntryPoint"));
            if (!plugin) {
                throw exception::InvalidLibrary("Failed to load plugin from: " + path);
            }
            if (std::filesystem::path(path).stem().string().size() <= 10) {
                throw exception::InvalidLibrary("Invalid plugin name: " + path + " (must start with 'raytracer_')");
            }
            std::string pluginName = std::filesystem::path(path).stem().string().substr(10);
            _plugins[pluginName].plugin = std::move(plugin);
            _loaders.push_back(std::move(loader));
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
            std::string pluginName = libData.data().name;
            if (_plugins.find(pluginName) != _plugins.end()) {
                _plugins[pluginName].libData = libData;
            }
        }
    }

    int Core::run() {
        try {
            if (!handleArgs()) {
                return 0;
            }
            openingPlugins();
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