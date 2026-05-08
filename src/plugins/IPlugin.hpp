/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPlugin
*/

#pragma once

#include "IObject.hpp"
#include "parsing/LibData.hpp"
#include <memory>
#include <vector>

namespace Raytracer::plugin {
    class IPlugin {
    public:
        virtual ~IPlugin() = default;

        virtual std::vector<std::unique_ptr<IObject>> create(data::LibData &_libData) = 0;

    protected:
    private:
    };
} // namespace Raytracer::plugin