/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IPrimitives
*/

#pragma once
#include <memory>
#include "LibData.hpp"

namespace Raytracer::plugin {
    class IPrimitives {
    public:
        virtual ~IPrimitives() = default;

        virtual std::unique_ptr<IPrimitives> init(data::LibData &_libData) = 0;
    protected:
    private:
    };
}