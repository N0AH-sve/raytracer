/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IObject
*/

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

namespace Raytracer::display {
    class IObject {
    public:
        virtual ~IObject() = default;

        virtual void draw(sf::RenderWindow &window) const = 0;
        virtual void setPosition(sf::Vector2f position) = 0;
    protected:
    private:
    };
}