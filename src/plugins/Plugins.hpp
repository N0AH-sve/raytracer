/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Plugin
*/

#pragma once
#include "IObject.hpp"
#include "IPlugin.hpp"
#include "LibData.hpp"
#include "loader/DLLoader.hpp"
#include <memory>
#include <string>
#include <vector>

namespace Raytracer::plugin {
    class Plugins {
    public:
        Plugins(std::string dirPath);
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
        void createObjectsFromLibData(data::LibData libData);
        std::map<std::string, PluginInfo> &pluginInfos() { return _pluginInfos; }

    protected:
    private:
        std::map<std::string, PluginInfo> _pluginInfos;
    };
} // namespace Raytracer::plugin