/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Render
*/

#include "Render.hpp"
#include "display/DisplayContext.hpp"
#include "display/object/IObject.hpp"
#include <SFML/Graphics.hpp>

namespace Raytracer::display {
    void Render::render() const {
        auto camera = _context.camera();
        if (!camera)
            return;
        auto pixels = camera->compute();
        auto [width, height] = camera->resolution();
        if (!camera->renderer().createPPM(pixels, static_cast<std::size_t>(width), static_cast<std::size_t>(height))) {
            std::cerr << "Failed to create render output." << std::endl;
        }
    }

    void Render::createRender() {
        _objects.clear();
        render();
    }

    Render::Render(DisplayContext &context) : _context(context) {
    }

    void Render::draw(sf::RenderWindow &window) {
        for (const auto &object : _objects) {
            object.draw(window);
        }
    }

    void Render::handleEvents(const sf::Event &event) {
    }
}