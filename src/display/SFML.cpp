/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SFML
*/

#include "SFML.hpp"
#include "exception/SFMLException.hpp"
#include "font/font_data.h"
#include <functional>
#include <map>
#include <memory>


namespace Raytracer::display {
    SFML::SFML(std::string &scene) : _currentScene(std::move(scene)) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

        _window.create(desktop, "Raytracer");
        _context.initContext({static_cast<float>(desktop.width), static_cast<float>(desktop.height)}, _currentScene, nullptr);
        if (!_font.loadFromMemory(assets_arial_ttf, assets_arial_ttf_len))
            throw Raytracer::exception::SFMLException("Failed to load font from memory");
        _menu = std::make_unique<Menu>(_context);
        _render = std::make_unique<Render>(_context);
        if (!_window.isOpen())
            throw Raytracer::exception::SFMLException("Failed to create SFML window");
    }

    SFML::~SFML() {
        stopActiveRender();
    }

    void SFML::run() {
        while (_window.isOpen()) {
            handleEvents();
            if (!_window.isOpen())
                break;
            draw();
            if (_currentWindow == MENU && _menu->isRendering()) {
                _fileHandler = std::make_unique<utils::File>(_context.currentScene());
                _context.setCamera(_fileHandler->camera());
                _render->createRender();
                _currentWindow = RENDER;
                _menu->setRendering(false);
            }
            if (_currentWindow == RENDER && _render->consumeMenuRequest()) {
                _currentWindow = MENU;
                stopActiveRender();
            }
            _window.display();
        }
    }

    void SFML::draw() {
        _window.clear(sf::Color{30, 30, 30});

        const std::map<WindowType, std::function<void()>> drawHandlers = {
            {MENU, [this]() {
                _menu->draw(_window);
            }},
            {RENDER, [this]() {
                _render->draw(_window);
            }},
        };
        const auto it = drawHandlers.find(_currentWindow);
        if (it != drawHandlers.end())
            it->second();
    }

    void SFML::handleBaseEvents() {
        if (_event.type == sf::Event::Closed) {
            stopActiveRender();
            _window.close();
        }
        if (_event.type == sf::Event::Resized)
            _context.setWindowSize(static_cast<float>(_event.size.width), static_cast<float>(_event.size.height));
        if (_event.type == sf::Event::KeyPressed && _event.key.code == sf::Keyboard::Escape) {
            stopActiveRender();
            _window.close();
        }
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

    void SFML::stopActiveRender() {
        if (_render)
            _render->stopRender();
        _context.setCamera(nullptr);
        _fileHandler.reset();
    }
}
