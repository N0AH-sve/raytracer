/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Menu
*/

#pragma once
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include "display/object/IObject.hpp"
#include <memory>
#include <vector>

namespace Raytracer::display {
    class Menu {
    public:
        Menu(const sf::Font &font);
        ~Menu() = default;
        void handleEvents();
        void draw(sf::RenderWindow &window);

    protected:
    private:
        std::vector<std::unique_ptr<IObject>> _objects;
        sf::Font _font;
        void createTexts();
        void createRectangles();
    };
}