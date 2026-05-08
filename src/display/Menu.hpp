/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Menu
*/

#pragma once
#include "display/DisplayContext.hpp"
#include "display/object/IObject.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include <vector>

namespace Raytracer::display {
    class Menu {
    public:
        Menu(const DisplayContext &context);
        ~Menu() = default;
        void handleEvents();
        void draw(sf::RenderWindow &window);

    protected:
    private:
        const DisplayContext &_context;
        std::vector<std::unique_ptr<IObject>> _objects;
        void createTexts();
        void createRectangles();
    };
}
