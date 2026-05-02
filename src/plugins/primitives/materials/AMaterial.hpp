/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AMaterial
*/

#pragma once
#include "AScatterer.hpp"
#include "plugins/IPlugin.hpp"
#include <vector>

namespace Raytracer::plugin {
    template <typename T>
    class AMaterial : public IPlugin, public AScatterer {
    public:
        AMaterial() = default;
        ~AMaterial() = default;

        std::vector<std::unique_ptr<IObject>> createClass(data::LibData &libData) {
            std::vector<std::unique_ptr<IObject>> objects;

            objects.push_back(std::make_unique<T>(libData.data()));
            return objects;
        }
        std::vector<std::unique_ptr<IObject>> create(data::LibData &libData) override { return createClass(libData); }

    protected:
    private:
    };
} // namespace Raytracer::plugin