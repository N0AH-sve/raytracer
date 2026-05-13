/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Text
*/

#pragma once
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include "IObject.hpp"

namespace Raytracer::display {
    class Text : public IObject {
        public:
            Text(std::string str, sf::Vector2f position, unsigned int size, const sf::Font &font);
            ~Text() = default;

            void draw(sf::RenderWindow &window) const override { window.draw(_text); };
            void setPosition(sf::Vector2f position) override { _text.setPosition(position); }
            static int getSize(sf::Vector2f windowSize, double size);
        protected:
        private:
            sf::Text _text;
        };
}
