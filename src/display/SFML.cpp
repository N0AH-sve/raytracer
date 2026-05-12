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
    SFML::SFML(std::string &scene, std::unique_ptr<Camera> camera) : _currentScene(std::move(scene)), _camera(std::move(camera)) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

        _window.create(desktop, "Raytracer");
        _context.initContext({static_cast<float>(desktop.width), static_cast<float>(desktop.height)},
            _currentScene, std::move(_camera));
        if (!_font.loadFromMemory(assets_arial_ttf, assets_arial_ttf_len))
            throw Raytracer::exception::SFMLException("Failed to load font from memory");
        _menu = std::make_unique<Menu>(_context);
        _render = std::make_unique<Render>(_context);
        if (!_window.isOpen())
            throw Raytracer::exception::SFMLException("Failed to create SFML window");
    }

    void SFML::run() {
        while (_window.isOpen()) {
            handleEvents();
            _window.clear(sf::Color{30, 30, 30});
            if (_currentWindow == MENU && _menu)
                _menu->draw(_window);
            if (_currentWindow == RENDER && _render)
                _render->draw(_window);
            if (_menu->isRendering()) {
                _currentWindow = RENDER;
                _render->createRender();
            }
            _window.display();
        }
    }

    void SFML::handleBaseEvents() {
        if (_event.type == sf::Event::Closed)
            _window.close();
        if (_event.type == sf::Event::Resized)
            _context.setWindowSize(static_cast<float>(_event.size.width), static_cast<float>(_event.size.height));
        if (_event.type == sf::Event::KeyPressed && _event.key.code == sf::Keyboard::Escape)
            _window.close();
    }

    void SFML::handleEvents() {
        while (_window.pollEvent(_event)) {
            handleBaseEvents();
            if (_currentWindow == MENU && _menu)
                _menu->handleEvents(_event);
            if (_currentWindow == RENDER && _render)
                _render->handleEvents(_event);
        }
    }
}
