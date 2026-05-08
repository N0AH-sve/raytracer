/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SFML
*/

#include "SFML.hpp"
#include "exception/SFMLException.hpp"
#include "font/font_data.h"

namespace Raytracer::display {
    SFML::SFML(std::string scene) : _currentScene(std::move(scene)) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

        _window.create(desktop, "Raytracer");
        _windowSize.first = static_cast<float>(desktop.width);
        _windowSize.second = static_cast<float>(desktop.height);
        if (!_font.loadFromMemory(assets_arial_ttf, assets_arial_ttf_len))
            throw Raytracer::exception::SFMLException("Failed to load font from memory");
        _menu = std::make_unique<Menu>(_font);
        if (!_window.isOpen())
            throw Raytracer::exception::SFMLException("Failed to create SFML window");
    }

    void SFML::run() {
        while (_window.isOpen()) {
            handleEvents();
            _window.clear(sf::Color::Black);
            if (_currentWindow == MENU && _menu)
                _menu->draw(_window);
            _window.display();
        }
    }

    void SFML::handleBaseEvents() {
        if (_event.type == sf::Event::Closed)
            _window.close();
        if (_event.type == sf::Event::Resized) {
            _windowSize.first = static_cast<float>(_event.size.width);
            _windowSize.second = static_cast<float>(_event.size.height);
        }
        if (_event.type == sf::Event::KeyPressed && _event.key.code == sf::Keyboard::Escape)
            _window.close();
    }

    void SFML::handleEvents() {
        while (_window.pollEvent(_event)) {
            handleBaseEvents();
            if (_currentWindow == MENU && _menu) {
                _menu->handleEvents();
            }
        }
    }
}
