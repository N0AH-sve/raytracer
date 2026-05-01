/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Plugin
*/

#include "Plugins.hpp"
#include "exception/InvalidLibrary.hpp"
#include "loader/DLLoader.hpp"
#include <filesystem>
#include <memory>
#include <string>

namespace Raytracer::plugin {
    Plugins::Plugins(std::string dirPath) {
        for (const auto &entry : std::filesystem::directory_iterator(dirPath)) {
            PluginInfo pluginInfo;
            if (entry.is_directory() || entry.path().extension() != ".so") {
                continue;
            }
            std::string path = entry.path().string();
            auto loader = std::make_unique<DLLoader<plugin::IPlugin>>(path);

            if (!loader->hasSymbol("myEntryPoint"))
                throw exception::InvalidLibrary("Symbol 'myEntryPoint' not found in: " + path);
            auto plugin = std::unique_ptr<plugin::IPlugin>(loader->getInstance("myEntryPoint"));
            if (!plugin)
                throw exception::InvalidLibrary("Failed to load plugin from: " + path);
            if (std::filesystem::path(path).stem().string().size() <= 10)
                throw exception::InvalidLibrary("Invalid plugin name: " + path + " (must start with 'raytracer_')");

            std::string name = std::filesystem::path(path).stem().string().substr(10);
            pluginInfo.plugin = std::move(plugin);
            pluginInfo.loader = std::move(loader);
            _pluginInfos[name] = std::move(pluginInfo);
        }
    }

    void Plugins::createObjectsFromLibDataAs(std::string name, data::LibData libData) {
        for (auto &pluginInfo : _pluginInfos) {
            if (pluginInfo.first == name) {
                auto objects = pluginInfo.second.plugin->create(libData);
                pluginInfo.second.objects = std::move(objects);
                break;
            }
        }
    }

    void Plugins::createObjectsFromLibData(data::LibData libData) {
        for (auto &pluginInfo : _pluginInfos) {
            if (pluginInfo.first != libData.data().name)
                continue;
            auto objects = pluginInfo.second.plugin->create(libData);
            pluginInfo.second.objects = std::move(objects);
            break;
        }
    }
} // namespace Raytracer::plugin