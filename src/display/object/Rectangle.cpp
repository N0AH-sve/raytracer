/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Rectangle
*/

#include "Rectangle.hpp"

namespace Raytracer::display {
    Rectangle::Rectangle(sf::Vector2f size, sf::Vector2f position, sf::Color color) {
        _shape.setSize(size);
        _shape.setPosition(position);
        _shape.setFillColor(color);
    }

    void Rectangle::setTexture(const sf::Texture &texture) {
        _texture = texture;
        _shape.setTexture(&_texture);
        _shape.setFillColor(sf::Color::White);
    }

    bool Rectangle::setTextureFromFile(const std::string &path) {
        if (!_texture.loadFromFile(path))
            return false;
        _shape.setTexture(&_texture);
        _shape.setFillColor(sf::Color::White);
        return true;
    }
}
