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

        void createObjectsFromLibData(data::LibData libData);
        std::vector<std::vector<std::unique_ptr<IObject>>> &objects() { return _objects; }
        std::vector<std::unique_ptr<plugin::IPlugin>> &plugins() { return _plugins; }
        std::vector<std::string> names() const { return _names; }

    protected:
    private:
        std::vector<std::unique_ptr<DLLoader<plugin::IPlugin>>> _loaders;
        std::vector<std::string> _names;
        std::vector<std::unique_ptr<plugin::IPlugin>> _plugins;
        std::vector<std::vector<std::unique_ptr<IObject>>> _objects;
    };
} // namespace Raytracer::plugin