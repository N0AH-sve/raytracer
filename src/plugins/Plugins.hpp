/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Plugin
*/

#pragma once
#include "IObject.hpp"
#include "IPlugin.hpp"
#include "loader/DLLoader.hpp"
#include "parsing/LibData.hpp"
#include "utils/RawValue.hpp"
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace Raytracer::plugin {
    class Plugins {
    public:
        Plugins(std::string dirPath);
        Plugins(std::string dirPath, std::string name, std::vector<data::LibData> &libDataList);
        Plugins() = default;
        ~Plugins() = default;
        Plugins(const Plugins &) = delete;
        Plugins &operator=(const Plugins &) = delete;
        Plugins(Plugins &&) = delete;
        Plugins &operator=(Plugins &&) = delete;

        struct PluginInfo {
            std::unique_ptr<DLLoader<plugin::IPlugin>> loader;
            std::unique_ptr<plugin::IPlugin> plugin;
            std::vector<std::unique_ptr<IObject>> objects;
        };

        void createObjectsFromLibDataAs(std::string name, data::LibData libData);
        void addObjectsFromLibData(data::LibData &libData);
        std::map<std::string, PluginInfo> &pluginInfos() { return _pluginInfos; }

    protected:
    private:
        void importLibDataFromFile(data::LibData::Data<utils::RawValue> &libData);
        void getLibDataFromPlugins(std::string name, std::vector<data::LibData> &libDataList);
        std::map<std::string, PluginInfo> _pluginInfos;
        std::filesystem::path _importBaseDirectory{"./scenes"};
        std::vector<std::filesystem::path> _importedFiles;
    };
} // namespace Raytracer::plugin
