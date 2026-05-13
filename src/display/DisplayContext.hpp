/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** DisplayContext
*/

#pragma once

#include "Camera.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include <string>
#include <utility>

namespace Raytracer::display {
    class DisplayContext {
    public:
        explicit DisplayContext(const sf::Font &font, std::string &currentScene) : _font(font), _currentScene(currentScene) {}
        ~DisplayContext() = default;

        const sf::Font &font() const { return _font; }
        const std::pair<float, float> &windowSize() const { return _layoutSize; }
        const std::pair<float, float> &actualWindowSize() const { return _windowSize; }
        void setWindowSize(float width, float height) { _windowSize = {width, height}; }
        void setCurrentScene(std::string scene) { _currentScene = std::move(scene); }
        void setCamera(std::shared_ptr<Camera> camera) { _camera = std::move(camera); }
        const std::string &currentScene() const { return _currentScene; }
        void initContext(std::pair<float, float> windowSize, std::string currentScene, std::shared_ptr<Camera> camera) {
            _windowSize = windowSize;
            _currentScene = std::move(currentScene);
            _camera = std::move(camera);
        }
        std::shared_ptr<Camera> cameraPtr() const { return _camera; }

    private:
        const sf::Font &_font;
        std::pair<float, float> _windowSize{0.0f, 0.0f};
        std::pair<float, float> _layoutSize{1920.0f, 1080.0f};
        std::string &_currentScene;
        std::shared_ptr<Camera> _camera;
    };
}
