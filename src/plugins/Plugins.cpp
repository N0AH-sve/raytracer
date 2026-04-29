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

            _names.push_back(std::filesystem::path(path).stem().string().substr(10));
            _plugins.push_back(std::move(plugin));
            _loaders.push_back(std::move(loader));
        }
    }

    void Plugins::createObjectsFromLibData(data::LibData libData) {
        for (std::size_t i = 0; i < _names.size(); ++i) {
            if (_names[i] != libData.data().name) {
                continue;
            }
            auto objects = _plugins[i]->create(libData);
            _objects.insert(
                _objects.end(), std::make_move_iterator(objects.begin()), std::make_move_iterator(objects.end()));
            break;
        }
    }
} // namespace Raytracer::plugin