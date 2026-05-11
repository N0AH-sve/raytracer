/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Menu
*/

#include "Menu.hpp"
#include <SFML/Graphics/Font.hpp>
#include "object/Text.hpp"

namespace Raytracer::display {

    void Menu::createTexts() {
        const auto &[width, height] = _context.windowSize();

        _objects.push_back(std::make_unique<Text>("Raytracer", sf::Vector2f{width * 0.37f, height * 0.02f}, Text::getSize({width, height}, 5), _context.font()));
        _objects.push_back(std::make_unique<Text>("Render", sf::Vector2f{width * 0.45f, height * 0.80f}, Text::getSize({width, height}, 3), _context.font()));
    }

    void Menu::createRectangles() {
        // Placeholder for rectangle creation logic
    }

    Menu::Menu(const DisplayContext &context) : _context(context) {
        createTexts();
        createRectangles();
    }

    void Menu::handleEvents() {
        // Placeholder for event handling logic
    }

    void Menu::draw(sf::RenderWindow &window) {
        for (const auto &object : _objects) {
            object->draw(window);
        }
    }
}
