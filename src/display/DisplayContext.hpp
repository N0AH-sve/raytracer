/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** DisplayContext
*/

#pragma once

#include <SFML/Graphics/Font.hpp>
#include <utility>

namespace Raytracer::display {
    class DisplayContext {
    public:
        explicit DisplayContext(const sf::Font &font) : _font(font) {}
        ~DisplayContext() = default;

        const sf::Font &font() const { return _font; }
        const std::pair<float, float> &windowSize() const { return _windowSize; }
        void setWindowSize(float width, float height) { _windowSize = {width, height}; }

    private:
        const sf::Font &_font;
        std::pair<float, float> _windowSize{0.0f, 0.0f};
    };
}
