/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** File
*/

#include "File.hpp"
#include "raytrace/ClassicIntegrator.hpp"
#include "exception/InvalidArgument.hpp"
#include "raytrace/BVHAccelerator.hpp"
#include "raytrace/PathIntegrator.hpp"
#include "utils/FuncObject.hpp"
#include <functional>
#include <map>


namespace Raytracer::utils {
    File::File(const std::string &scene) {
        _plugins = std::make_unique<plugin::Plugins>("./plugins", scene, _libDataList);
        setupCamera();
        setupRenderer();
    }

    void File::setupCamera() {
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

        _accelerator = std::make_unique<BVHAccelerator>(getSceneObjects());
        _camera = std::make_shared<Camera>(*origin, *screen, *_accelerator, getLights());
    }

    void File::setupRenderer() {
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

    Camera::ObjectList File::getSceneObjects() const {
        Camera::ObjectList objects;
        auto it = _plugins->pluginInfos().find("primitives");
        if (it != _plugins->pluginInfos().end()) {
            for (const auto &uptr : it->second.objects)
                objects.push_back(uptr.get());
        }
        return objects;
    }

    Camera::LightList File::getLights() const {
        Camera::LightList lights;
        auto it = _plugins->pluginInfos().find("lights");
        if (it != _plugins->pluginInfos().end()) {
            for (const auto &uptr : it->second.objects)
                lights.push_back(uptr.get());
        }
        return lights;
    }

}
