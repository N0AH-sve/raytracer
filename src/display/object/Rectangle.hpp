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
#include <SFML/Graphics/Texture.hpp>
#include <string>

namespace Raytracer::display {
    class Rectangle : public IObject{
    public:
        Rectangle(sf::Vector2f size, sf::Vector2f position, sf::Color color);
        ~Rectangle() = default;

        void draw(sf::RenderWindow &window) const override { window.draw(_shape); };
        void setOutline(sf::Color color, float thickness) { _shape.setOutlineColor(color); _shape.setOutlineThickness(thickness); }
        void setPosition(sf::Vector2f position) override { _shape.setPosition(position); }
        void setTexture(const sf::Texture &texture);
        bool setTextureFromFile(const std::string &path);
        bool hitbox(const sf::Vector2f &point) const {
            return _shape.getGlobalBounds().contains(point);
        }
    protected:
    private:
        sf::RectangleShape _shape;
        sf::Texture _texture;
    };
}
