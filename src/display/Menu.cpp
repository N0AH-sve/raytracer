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
        _objects.push_back(std::make_unique<Text>("Raytracer", sf::Vector2f{100.0f, 50.0f}, 50, _font));
        _objects.push_back(std::make_unique<Text>("Start", sf::Vector2f{100.0f, 150.0f}, 30, _font));
        _objects.push_back(std::make_unique<Text>("Settings", sf::Vector2f{100.0f, 200.0f}, 30, _font));
        _objects.push_back(std::make_unique<Text>("Exit", sf::Vector2f{100.0f, 250.0f}, 30, _font));
    }

    void Menu::createRectangles() {
        // Placeholder for rectangle creation logic
    }

    Menu::Menu(const sf::Font &font) : _font(font) {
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
