/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Render
*/

#include "Render.hpp"
#include "display/DisplayContext.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <memory>
#include <random>
#include <thread>
#include <vector>
#include "exception/SFMLException.hpp"
#include "object/Rectangle.hpp"

namespace Raytracer::display {
    Render::Render(DisplayContext &context) : _context(context) {
        createRectangles();
    }

    Render::~Render() {
        stopRender();
    }

    void Render::createRectangles() {
        const auto &[width, height] = _context.windowSize();

        std::unique_ptr<Rectangle> returnButton = std::make_unique<Rectangle>(sf::Vector2f{width * 0.07f, height * 0.1f},
        sf::Vector2f{width * 0.02f, height * 0.02f}, sf::Color(50, 50, 50));
        returnButton->setTextureFromFile("assets/arrow_return.png");
        _objects["returnButton"] = std::move(returnButton);
    }

    void Render::joinWorkers() {
        for (auto &worker : _workers) {
            if (worker.joinable())
                worker.join();
        }
        _workers.clear();
    }

    void Render::reset() {
        joinWorkers();
        _workers.clear();
        _activeCamera.reset();

        std::lock_guard<std::mutex> lock(_pendingMutex);
        _pendingPixels.clear();

        _isRendering = false;
        _completedPixels = 0;
        _hasTexture = false;
        _ppmWritten = false;
        _renderedPixels.clear();
        _renderedPixels.assign(static_cast<std::size_t>(_width * _height), Color{0, 0, 0});
        _rgbaPixels.clear();
        _rgbaPixels.assign(static_cast<std::size_t>(_width * _height * 4), 0);
        _texture.create(static_cast<unsigned>(_width), static_cast<unsigned>(_height));
        _texture.update(_rgbaPixels.data());
        _texture.setSmooth(true);
        _sprite.setTexture(_texture, true);
        _hasTexture = true;
    }

    void Render::stopRender() {
        _windowClosed = true;
        _menu = true;
        joinWorkers();

        std::lock_guard<std::mutex> lock(_pendingMutex);
        _pendingPixels.clear();

        _isRendering = false;
        _completedPixels = 0;
        _activeCamera.reset();
    }

    void Render::createRender() {
        auto camera = _context.cameraPtr();
        if (!camera)
            throw exception::SFMLException("No camera found in context for rendering");
        _menu = false;
        _windowClosed = false;
        _numThreads = camera->threadCount();
        joinWorkers();
        startRender(std::move(camera));
    }

    void Render::jobThread(const std::shared_ptr<Camera> &camera, unsigned threadIndex, unsigned threadCount, std::mt19937 rng) {
        std::vector<PixelUpdate> localUpdates;
        localUpdates.reserve(static_cast<std::size_t>(_width));
        for (int y = static_cast<int>(threadIndex); y < _height; y += static_cast<int>(threadCount)) {
            localUpdates.clear();
            for (int x = 0; x < _width; ++x) {
                const auto color = camera->computePixel(x, y, rng);
                _renderedPixels[static_cast<std::size_t>(y * _width + x)] = color;
                localUpdates.push_back({x, y, color});
                if (_windowClosed || _menu)
                    return;
            }
            std::lock_guard<std::mutex> lock(_pendingMutex);
            _pendingPixels.insert(_pendingPixels.end(), localUpdates.begin(), localUpdates.end());
            _completedPixels.fetch_add(localUpdates.size());
        }
    }

    void Render::startRender(std::shared_ptr<Camera> camera) {
        camera->prepareFrame();
        auto [width, height] = camera->resolution();
        _width = width;
        _height = height;
        reset();
        _activeCamera = std::move(camera);
        _isRendering = true;

        std::mt19937 masterRng{std::random_device{}()};
        const auto threadCount = std::min<unsigned>(_numThreads, static_cast<unsigned>(std::max(1, _height)));
        _workers.reserve(threadCount);

        for (unsigned t = 0; t < threadCount; t++) {
            _workers.emplace_back([this, camera = _activeCamera, t, threadCount, rng = std::mt19937{masterRng()}]() mutable {
                jobThread(camera, t, threadCount, rng);
            });
        }
    }

    void Render::applyPendingPixels() {
        std::vector<PixelUpdate> updates;

        std::lock_guard<std::mutex> lock(_pendingMutex);
        updates.swap(_pendingPixels);

        if (updates.empty())
            return;
        for (const auto &pixel : updates) {
            const auto index = static_cast<std::size_t>((pixel.y * _width + pixel.x) * 4);
            _rgbaPixels[index] = pixel.color.r();
            _rgbaPixels[index + 1] = pixel.color.g();
            _rgbaPixels[index + 2] = pixel.color.b();
            _rgbaPixels[index + 3] = pixel.color.a();
        }
        _texture.update(_rgbaPixels.data());
    }

    void Render::draw(sf::RenderWindow &window) {
        if (_showControls) {
            for (const auto &object : _objects) {
                object.second->draw(window);
            }
        }
        applyPendingPixels();
        if (!_hasTexture)
            return;
        updateSpriteScale(window);
        window.draw(_sprite);
        if (_isRendering && _completedPixels >= static_cast<std::size_t>(_width * _height)) {
            joinWorkers();
            _isRendering = false;
        }
        if (!_isRendering && !_ppmWritten) {
            if (_writePpmOnComplete && _activeCamera)
                _activeCamera->renderer().createPPM(_renderedPixels, static_cast<std::size_t>(_width), static_cast<std::size_t>(_height));
            _ppmWritten = true;
            _activeCamera.reset();
        }
    }

    void Render::updateSpriteScale(sf::RenderWindow &window) {
        if (_width <= 0 || _height <= 0)
            return;
        (void)window;
        const auto &[width, height] = _context.windowSize();
        if (_useFixedTextureSize) {
            _sprite.setScale(_textureDisplayWidth / static_cast<float>(_width),
                             _textureDisplayHeight / static_cast<float>(_height));
        } else {
            _sprite.setScale(width * static_cast<float>(_deltaTextureX) / static_cast<float>(_width),
                             height * static_cast<float>(_deltaTextureY) / static_cast<float>(_height));
        }
        _sprite.setPosition(width * static_cast<float>(_posTextureX), height * static_cast<float>(_posTextureY));
    }

    void Render::handleEvents(const sf::Event &event) {
        if (event.type == sf::Event::Closed)
            _windowClosed = true;
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            auto mousePos = sf::Vector2f(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
            if (dynamic_cast<Raytracer::display::Rectangle *>(_objects["returnButton"].get())->hitbox(mousePos)) {
                _menu = true;
                reset();
                _ppmWritten = true;
            }
        }
    }

    bool Render::consumeMenuRequest() {
        return _menu.exchange(false);
    }
}
