/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SFML
*/

#include "SFML.hpp"
#include "exception/SFMLException.hpp"
#include "font/font_data.h"
#include <SFML/Graphics/View.hpp>
#include <algorithm>
#include <functional>
#include <map>
#include <memory>


namespace Raytracer::display {
    SFML::SFML(std::string &scene) : _currentScene(std::move(scene)) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

        _window.create(desktop, "Raytracer");
        _context.initContext({static_cast<float>(desktop.width), static_cast<float>(desktop.height)}, _currentScene, nullptr);
        updateLetterboxView();
        if (!_font.loadFromMemory(assets_arial_ttf, assets_arial_ttf_len))
            throw Raytracer::exception::SFMLException("Failed to load font from memory");
        _render = std::make_unique<Render>(_context);
        _menu = std::make_unique<Menu>(_context);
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
            if (_currentWindow == RENDER && _render->consumeMenuRequest()) {
                _currentWindow = MENU;
                stopActiveRender();
                startMenuPreview();
            }
            if (_currentWindow == MENU && _menu->isRendering()) {
                startFullRender();
                _currentWindow = RENDER;
                _menu->setRendering(false);
            } else if (_currentWindow == MENU && _menu->consumePreviewRequest()) {
                startMenuPreview();
            }
            draw();
            _window.display();
        }
    }

    void SFML::draw() {
        _window.clear(sf::Color{30, 30, 30});
        _window.setView(_letterboxView);

        const std::map<WindowType, std::function<void()>> drawHandlers = {
            {MENU, [this]() {
                _menu->draw(_window);
                _render->draw(_window);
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
        if (_event.type == sf::Event::Resized) {
            _context.setWindowSize(static_cast<float>(_event.size.width), static_cast<float>(_event.size.height));
            updateLetterboxView();
        }
        if (_event.type == sf::Event::KeyPressed && _event.key.code == sf::Keyboard::Escape) {
            stopActiveRender();
            _window.close();
        }
    }

    void SFML::handleEvents() {
        while (_window.pollEvent(_event)) {
            handleBaseEvents();
            auto mappedEvent = mapEventToLetterbox(_event);
            if (_currentWindow == MENU && _menu)
                _menu->handleEvents(mappedEvent);
            if (_currentWindow == RENDER && _render)
                _render->handleEvents(mappedEvent);
        }
    }

    void SFML::stopActiveRender() {
        if (_render)
            _render->stopRender();
        _context.setCamera(nullptr);
        _fileHandler.reset();
    }

    void SFML::startMenuPreview() {
        stopActiveRender();
        _fileHandler = std::make_unique<utils::File>(_context.currentScene());
        auto camera = _fileHandler->camera();
        camera->setResolution(250, 140);
        _context.setCamera(camera);
        _render->setControlsVisible(false);
        _render->setPpmOutputEnabled(false);
        _render->setTexturePositionDelta(0.453, 0.195, 0.473, 0.53);
        _render->createRender();
    }

    void SFML::startFullRender() {
        stopActiveRender();
        _fileHandler = std::make_unique<utils::File>(_context.currentScene());
        auto camera = _fileHandler->camera();
        camera->clearResolutionOverride();
        _context.setCamera(camera);
        _render->setControlsVisible(true);
        _render->setPpmOutputEnabled(true);
        _render->setTexturePositionDelta(0.1, 0.1, 0.8, 0.8);
        _render->createRender();
    }

    void SFML::updateLetterboxView() {
        constexpr float targetRatio = 16.0f / 9.0f;
        const auto &[layoutWidth, layoutHeight] = _context.windowSize();
        const auto windowSize = _window.getSize();
        const auto windowWidth = std::max(1u, windowSize.x);
        const auto windowHeight = std::max(1u, windowSize.y);
        const float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);

        float viewportWidth = 1.0f;
        float viewportHeight = 1.0f;
        float viewportX = 0.0f;
        float viewportY = 0.0f;

        if (windowRatio > targetRatio) {
            viewportWidth = targetRatio / windowRatio;
            viewportX = (1.0f - viewportWidth) * 0.5f;
        } else if (windowRatio < targetRatio) {
            viewportHeight = windowRatio / targetRatio;
            viewportY = (1.0f - viewportHeight) * 0.5f;
        }

        _letterboxView = sf::View(sf::FloatRect(0.0f, 0.0f, layoutWidth, layoutHeight));
        _letterboxView.setViewport(sf::FloatRect(viewportX, viewportY, viewportWidth, viewportHeight));
    }

    sf::Event SFML::mapEventToLetterbox(const sf::Event &event) const {
        auto mapped = event;
        auto mapPixel = [this](int x, int y) {
            return _window.mapPixelToCoords(sf::Vector2i{x, y}, _letterboxView);
        };

        if (mapped.type == sf::Event::MouseButtonPressed || mapped.type == sf::Event::MouseButtonReleased) {
            const auto pos = mapPixel(mapped.mouseButton.x, mapped.mouseButton.y);
            mapped.mouseButton.x = static_cast<int>(pos.x);
            mapped.mouseButton.y = static_cast<int>(pos.y);
        } else if (mapped.type == sf::Event::MouseMoved) {
            const auto pos = mapPixel(mapped.mouseMove.x, mapped.mouseMove.y);
            mapped.mouseMove.x = static_cast<int>(pos.x);
            mapped.mouseMove.y = static_cast<int>(pos.y);
        } else if (mapped.type == sf::Event::MouseWheelScrolled) {
            const auto pos = mapPixel(mapped.mouseWheelScroll.x, mapped.mouseWheelScroll.y);
            mapped.mouseWheelScroll.x = static_cast<int>(pos.x);
            mapped.mouseWheelScroll.y = static_cast<int>(pos.y);
        }
        return mapped;
    }
}
