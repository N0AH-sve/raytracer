/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Core
*/

#include "Core.hpp"
#include "FileParsing.hpp"
#include "exception/InvalidArgument.hpp"
#include "utils/FuncObject.hpp"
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
        const std::map<std::string, utils::FuncObject> setters = {
            {"mode",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<std::string>(data.value) &&
                     std::get<std::string>(data.value) == "pathtracer")
                     _camera->setMode(Camera::RenderMode::PathTrace);
             }},
            {"samples",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<int>(data.value))
                     _camera->setSamplesPerPixel(std::get<int>(data.value));
             }},
            {"depth",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<int>(data.value))
                     _camera->setMaxDepth(std::get<int>(data.value));
             }},
            {"background", [this](const data::LibData::Data<utils::RawValue> &data) {
                 Color bg;
                 bg.setColor(data);
                 _camera->setBackgroundColor(bg);
             }},
            {"threads", [this](const data::LibData::Data<utils::RawValue> &data) {
                 if (std::holds_alternative<int>(data.value))
                     _camera->setThreadCount(static_cast<unsigned>(std::get<int>(data.value)));
             }}};

        for (const auto &libData : _libDataList) {
            if (libData.data().name != "renderer")
                continue;
            for (const auto &param : libData.data().parameters) {
                auto it = setters.find(param.name);
                if (it != setters.end())
                    it->second(param);
            }
            return;
        }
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