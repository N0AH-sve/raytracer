/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Rectangle
*/

#pragma once

#include "IObject.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

namespace Raytracer::display {
    class Rectangle : public IObject{
    public:
        Rectangle(sf::Vector2f size, sf::Vector2f position, sf::Color color);
        ~Rectangle() = default;

        void draw(sf::RenderWindow &window) override { window.draw(_shape); };
    protected:
    private:
        sf::RectangleShape _shape;
    };
}