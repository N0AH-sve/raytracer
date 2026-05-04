/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AMaterialDecorator
*/

#pragma once
#include "ADecorator.hpp"
#include "plugins/IPlugin.hpp"
#include <vector>

namespace Raytracer::plugin {
    template <typename T>
    class AMaterialDecorator : public IPlugin, public ADecorator {
    public:
        AMaterialDecorator() = default;
        ~AMaterialDecorator() = default;

        std::vector<std::unique_ptr<IObject>> create(data::LibData &libData) override {
            std::vector<std::unique_ptr<IObject>> objects;
            objects.push_back(std::make_unique<T>(libData.data()));
            return objects;
        }
    };
} // namespace Raytracer::plugin
