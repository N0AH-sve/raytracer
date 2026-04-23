/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** PrimitivesFactory
*/

#pragma once
#include "IPrimitives.hpp"
#include "LibData.hpp"
#include <map>
#include <memory>

namespace Raytracer::plugin {
    class PrimitivesFactory {
    public:
        PrimitivesFactory();
        ~PrimitivesFactory() = default;
        std::map<std::string, std::unique_ptr<IPrimitives>(*)(data::LibData &)> _creators;
    protected:
    private:
    };
}