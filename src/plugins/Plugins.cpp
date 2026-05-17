/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Plugin
*/

#include "Plugins.hpp"
#include "exception/InvalidFile.hpp"
#include "exception/InvalidLibrary.hpp"
#include "loader/DLLoader.hpp"
#include "parsing/FileParsing.hpp"
#include "parsing/LibData.hpp"
#include "utils/RawValue.hpp"
#include <filesystem>
#include <iterator>
#include <memory>
#include <string>
#include <variant>
#include <vector>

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

    Plugins::Plugins(std::string dirPath, std::string name, std::vector<data::LibData> &libDataList)
        : Plugins(std::move(dirPath)) {
        getLibDataFromPlugins(name, libDataList);
    }

    void Plugins::createObjectsFromLibDataAs(std::string name, data::LibData libData) {
        for (auto &pluginInfo : _pluginInfos) {
            if (pluginInfo.first == name) {
                try {
                    auto objects = pluginInfo.second.plugin->create(libData);
                    pluginInfo.second.objects = std::move(objects);
                } catch (const std::exception &e) {
                    throw exception::InvalidFile("Invalid configuration for '" + name + "': " + e.what());
                } catch (...) {
                    throw exception::InvalidFile("Invalid configuration for '" + name + "': unknown plugin error");
                }
                break;
            }
        }
    }

    void Plugins::addObjectsFromLibData(data::LibData &libData) {
        if (libData.data().name == "import") {
            importLibDataFromFile(libData.data());
            return;
        }
        for (auto &pluginInfo : _pluginInfos) {
            if (pluginInfo.first != libData.data().name)
                continue;
            try {
                auto objects = pluginInfo.second.plugin->create(libData);
                pluginInfo.second.objects.insert(pluginInfo.second.objects.end(),
                                                 std::make_move_iterator(objects.begin()),
                                                 std::make_move_iterator(objects.end()));
            } catch (const std::exception &e) {
                throw exception::InvalidFile("Invalid configuration for '" + libData.data().name + "': " + e.what());
            } catch (...) {
                throw exception::InvalidFile("Invalid configuration for '" + libData.data().name + "': unknown plugin error");
            }
            break;
        }
    }

    void Plugins::importLibDataFromFile(data::LibData::Data<utils::RawValue> &libData) {
        data::LibData::Data<utils::RawValue> files = libData.parameters[0];

        if (files.name != "files")
            throw exception::InvalidFile("Invalid import parameter: 'files' array is required");

        for (const auto &param : files.parameters) {
            if (!std::holds_alternative<std::string>(param.value))
                throw exception::InvalidFile("Invalid import file entry: expected a string path");
            std::filesystem::path filePath = std::get<std::string>(param.value);
            if (filePath.is_relative())
                filePath = _importBaseDirectory / filePath;
            if (!std::filesystem::exists(filePath))
                throw exception::InvalidFile("Import file does not exist: " + filePath.string());
            if (std::find(_importedFiles.begin(), _importedFiles.end(), filePath) != _importedFiles.end())
                throw exception::InvalidFile("Import file already imported: " + filePath.string());

            auto fileParser = data::FileParsing(filePath.string());
            auto importedLibDataList = fileParser.parseFile();
            for (auto &importedLibData : importedLibDataList) {
                addObjectsFromLibData(importedLibData);
            }
            _importedFiles.push_back(filePath);
        }
    }

    void Plugins::getLibDataFromPlugins(std::string name, std::vector<data::LibData> &libDataList) {
        const std::filesystem::path scenePath(name);

        _importBaseDirectory = scenePath.parent_path().empty() ? "." : scenePath.parent_path();
        auto fileParser = data::FileParsing(name);
        libDataList = fileParser.parseFile();
        for (auto &libData : libDataList) {
            addObjectsFromLibData(libData);
        }
    }
} // namespace Raytracer::plugin
