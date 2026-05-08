/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include "FileParsing.hpp"
#include "exception/InvalidArgument.hpp"
#include "raytrace/ClassicIntegrator.hpp"
#include "raytrace/PathIntegrator.hpp"
#include "utils/FuncObject.hpp"
#include <filesystem>
#include <functional>
#include <iostream>
#include <map>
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

    void Core::setupCamera() {
        plugin::OriginPOV *origin = nullptr;
        plugin::Screen *screen = nullptr;

        for (auto &[name, info] : _plugins->pluginInfos()) {
            if (name == "camera") {
                for (const auto &obj : info.objects) {
                    if (auto ptr = dynamic_cast<plugin::OriginPOV *>(obj.get())) {
                        origin = ptr;
                    } else if (auto ptr = dynamic_cast<plugin::Screen *>(obj.get())) {
                        screen = ptr;
                    }
                }
            }
        }
        if (!origin || !screen)
            throw exception::InvalidArgument("Camera setup failed: missing OriginPOV or Screen");

        _camera = std::make_unique<Camera>(*origin, *screen);
    }

    void Core::getLibDataFromPlugins() {
        auto fileParser = data::FileParsing(_arg);
        _libDataList = fileParser.parseFile();
        for (auto &libData : _libDataList) {
            _plugins->createObjectsFromLibData(libData);
        }
    }

    void Core::setupRenderer() {
        const data::LibData::Data<utils::RawValue> *rendererData = nullptr;
        for (const auto &libData : _libDataList) {
            if (libData.data().name == "renderer") {
                rendererData = &libData.data();
                break;
            }
        }
        if (!rendererData) {
            _camera->setIntegrator(std::make_unique<ClassicIntegrator>());
            return;
        }

        std::string mode;
        Color background{255, 255, 255};
        int samples = -1, depth = -1, threads = -1;

        std::map<std::string, utils::FuncObject> parsers = {
            {"mode", [&](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<std::string>(d.value))
                    mode = std::get<std::string>(d.value);
            }},
            {"background", [&](const data::LibData::Data<utils::RawValue> &d) {
                background.setColor(d);
            }},
            {"samples", [&](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<int>(d.value))
                    samples = std::get<int>(d.value);
            }},
            {"depth", [&](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<int>(d.value))
                    depth = std::get<int>(d.value);
            }},
            {"threads", [&](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<int>(d.value))
                    threads = std::get<int>(d.value);
            }},
        };
        utils::applySetters(*rendererData, parsers);

        const std::map<std::string, std::function<std::unique_ptr<IIntegrator>()>> integrators = {
            {"classic", [&]() {
                return std::make_unique<ClassicIntegrator>();
            }},
            {"pathtracer", [&]() {
                auto path = std::make_unique<PathIntegrator>();
                path->setBackgroundColor(background);
                return path;
            }},
        };

        auto it = integrators.find(mode);
        _camera->setIntegrator(it != integrators.end() ? it->second()
                                                        : std::make_unique<ClassicIntegrator>());

        if (samples > 0)
            _camera->setSamplesPerPixel(samples);
        if (depth > 0)
            _camera->setMaxDepth(depth);
        if (threads > 0)
            _camera->setThreadCount(static_cast<unsigned>(threads));
    }

    Camera::ObjectList Core::getSceneObjects() const {
        Camera::ObjectList objects;
        auto it = _plugins->pluginInfos().find("primitives");
        if (it != _plugins->pluginInfos().end()) {
            for (const auto &uptr : it->second.objects)
                objects.push_back(uptr.get());
        }
        return objects;
    }

    Camera::LightList Core::getLights() const {
        Camera::LightList lights;
        auto it = _plugins->pluginInfos().find("lights");
        if (it != _plugins->pluginInfos().end()) {
            for (const auto &uptr : it->second.objects)
                lights.push_back(uptr.get());
        }
        return lights;
    }

    int Core::run() {
        try {
            if (!handleArgs())
                return 0;
            _plugins = std::make_unique<plugin::Plugins>("./plugins");
            getLibDataFromPlugins();
            setupCamera();
            setupRenderer();
            _camera->render(getSceneObjects(), getLights());
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 84;
        }
        return 0;
    }
} // namespace Raytracer
