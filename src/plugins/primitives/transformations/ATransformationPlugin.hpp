/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ATransformationPlugin
*/

#pragma once
#include "ATransformation.hpp"
#include "IObject.hpp"
#include "plugins/IPlugin.hpp"
#include <memory>
#include <vector>

namespace Raytracer::plugin {
    template <typename T>
    class ATransformationPlugin : public IPlugin, public ATransformation {
    public:
        std::vector<std::unique_ptr<IObject>> create(data::LibData &libData) override {
            std::vector<std::unique_ptr<IObject>> objects;
            objects.push_back(std::make_unique<T>(libData.data()));
            return objects;
        }
    };
} // namespace Raytracer::plugin