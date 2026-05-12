/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Render
*/

#pragma once
#include "display/DisplayContext.hpp"
#include "display/object/IObject.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

namespace Raytracer::display {
    class Render {
    public:
        Render(DisplayContext &context);
        ~Render() = default;

        void draw(sf::RenderWindow &window);
        void handleEvents(const sf::Event &event);
        void createRender();
        void render() const;
    protected:
    private:
        DisplayContext &_context;
        std::vector<IObject> _objects;
    };
}