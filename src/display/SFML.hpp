/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SFML
*/

#pragma once
#include "Camera.hpp"
#include "display/DisplayContext.hpp"
#include "display/Menu.hpp"
#include "display/Render.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Window.hpp>
#include <memory>
#include <string>

namespace Raytracer::display {
    class SFML {
    public:
        SFML(std::string &scene, std::unique_ptr<Camera> camera);
        ~SFML() = default;

        void run();
        const sf::Font &getFont() { return _font; }
    protected:
    private:
        enum WindowType {
            MENU,
            RENDER
        };

        sf::RenderWindow _window;
        sf::Event _event;
        sf::Font _font;
        DisplayContext _context{_font};
        std::unique_ptr<Menu> _menu;
        std::unique_ptr<Render> _render;
        WindowType _currentWindow{MENU};
        std::string _currentScene;
        std::unique_ptr<Camera> _camera;

        void handleBaseEvents();
        void handleEvents();
};
}
