/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** APrimitives
*/

#pragma once
#include "IPrimitives.hpp"
#include "utils/Color.hpp"

namespace Raytracer::plugin {
    class APrimitives : public IPrimitives {
    public:
        APrimitives();
        ~APrimitives();

        [[nodiscard]] Color color() const;
        void setColor(const Color &color);

    protected:
    private:
        Color _color;
    };
}