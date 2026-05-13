/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SFML
*/

#pragma once
#include "display/DisplayContext.hpp"
#include "display/Menu.hpp"
#include "display/Render.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Window.hpp>
#include <memory>
#include <string>
#include "utils/File.hpp"


namespace Raytracer::display {
    class SFML {
    public:
        SFML(std::string &scene);
        ~SFML();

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
        sf::View _letterboxView;
        sf::Font _font;
        std::string _currentScene;
        DisplayContext _context{_font, _currentScene};
        std::unique_ptr<Menu> _menu;
        std::unique_ptr<Render> _render;
        WindowType _currentWindow{MENU};
        std::unique_ptr<utils::File> _fileHandler;

        void handleBaseEvents();
        void handleEvents();
        void draw();
        void stopActiveRender();
        void startMenuPreview();
        void startFullRender();
        void updateLetterboxView();
        sf::Event mapEventToLetterbox(const sf::Event &event) const;
    };
}
