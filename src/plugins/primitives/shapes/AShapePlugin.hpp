/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AShapePlugin
*/

#pragma once
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {
    template <typename T>
    class AShapePlugin : public IPlugin {
    public:
        AShapePlugin() = default;
        ~AShapePlugin() = default;

        std::vector<std::unique_ptr<IObject>> createClass(data::LibData &_libData) {
            std::vector<std::unique_ptr<IObject>> objects;
            auto data = _libData.data();
            for (auto &param : _libData.data().parameters) {
                objects.push_back(std::make_unique<T>(param));
            }
            return objects;
        }
        std::vector<std::unique_ptr<IObject>> create(data::LibData &_libData) override { return createClass(_libData); }

    protected:
    private:
    };
} // namespace Raytracer::plugin