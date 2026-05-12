/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** DisplayContext
*/

#pragma once

#include "Camera.hpp"
#include <SFML/Graphics/Font.hpp>
#include <memory>
#include <utility>

namespace Raytracer::display {
    class DisplayContext {
    public:
        explicit DisplayContext(const sf::Font &font) : _font(font) {}
        ~DisplayContext() = default;

        const sf::Font &font() const { return _font; }
        const std::pair<float, float> &windowSize() const { return _windowSize; }
        void setWindowSize(float width, float height) { _windowSize = {width, height}; }
        void setcurrentScene(std::string scene) { _currentScene = std::move(scene); }
        void setCamera(std::unique_ptr<Camera> camera) { _camera = std::move(camera); }
        const std::string &currentScene() const { return _currentScene; }
        void initContext(std::pair<float, float> windowSize, std::string currentScene, std::unique_ptr<Camera> camera) {
            _windowSize = windowSize;
            _currentScene = std::move(currentScene);
            _camera = std::move(camera);
        }
        Camera *camera() const { return _camera.get(); }

    private:
        const sf::Font &_font;
        std::pair<float, float> _windowSize{0.0f, 0.0f};
        std::string _currentScene;
        std::unique_ptr<Camera> _camera;
    };
}
