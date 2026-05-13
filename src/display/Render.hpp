/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Render
*/

#pragma once
#include "Camera.hpp"
#include "display/DisplayContext.hpp"
#include "display/object/IObject.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <thread>
#include <vector>

namespace Raytracer::display {
    class Render {
    public:
        Render(DisplayContext &context);
        ~Render();

        void draw(sf::RenderWindow &window);
        void handleEvents(const sf::Event &event);
        void createRender();
        void setupRenderer();
        void reset();
        void stopRender();
        bool consumeMenuRequest();
        void setTexturePositionDelta(double posX, double posY, double deltaX, double deltaY) {
            _useFixedTextureSize = false;
            _posTextureX = std::clamp(posX, 0.0, 1.0);
            _posTextureY = std::clamp(posY, 0.0, 1.0);
            _deltaTextureX = std::clamp(deltaX, 0.0, 1.0);
            _deltaTextureY = std::clamp(deltaY, 0.0, 1.0);
        }
        void setControlsVisible(bool visible) { _showControls = visible; }
        void setPpmOutputEnabled(bool enabled) { _writePpmOnComplete = enabled; }

        void setThreadCount(unsigned n) { _numThreads = std::max(1u, n); }
    protected:
    private:
        struct PixelUpdate {
            int x;
            int y;
            Color color;
        };

        void startRender(std::shared_ptr<Camera> camera);
        void joinWorkers();
        void applyPendingPixels();
        void updateSpriteScale(sf::RenderWindow &window);
        void jobThread(const std::shared_ptr<Camera> &camera, unsigned threadIndex, unsigned threadCount, std::mt19937 rng);
        void createRectangles();

        unsigned _numThreads{std::max(1u, std::thread::hardware_concurrency())};
        DisplayContext &_context;
        std::vector<std::thread> _workers;
        std::vector<std::uint8_t> _rgbaPixels;
        std::vector<Color> _renderedPixels;
        std::vector<PixelUpdate> _pendingPixels;
        std::mutex _pendingMutex;
        std::atomic<bool> _isRendering{false};
        std::atomic<std::size_t> _completedPixels{0};
        sf::Texture _texture;
        sf::Sprite _sprite;
        std::map<std::string, std::unique_ptr<IObject>> _objects;
        double _posTextureX{0.45};
        double _posTextureY{0.19};
        double _deltaTextureX{0.48};
        double _deltaTextureY{0.54};
        bool _useFixedTextureSize{false};
        float _textureDisplayWidth{192.0f};
        float _textureDisplayHeight{108.0f};
        int _width{0};
        int _height{0};
        bool _hasTexture{false};
        bool _ppmWritten{false};
        bool _showControls{true};
        bool _writePpmOnComplete{true};
        std::atomic<bool> _menu{false};
        std::atomic<bool> _windowClosed{false};
        std::shared_ptr<Camera> _activeCamera;
    };
}
