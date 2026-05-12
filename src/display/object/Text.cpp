/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Text
*/

#include "Text.hpp"

namespace Raytracer::display {
    Text::Text(std::string str, sf::Vector2f position, unsigned int size, const sf::Font &font) {
        _text.setFont(font);
        _text.setString(str);
        _text.setCharacterSize(size);
        _text.setPosition(position);
    }

    int Text::getSize(sf::Vector2f windowSize, double size) {
        return windowSize.x * size / 100;
    }
}
