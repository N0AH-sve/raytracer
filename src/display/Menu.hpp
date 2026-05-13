/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Menu
*/

#pragma once
#include "display/DisplayContext.hpp"
#include "display/object/IObject.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <atomic>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace Raytracer::display {
    class Menu {
    public:
        Menu(DisplayContext &context);
        ~Menu() = default;
        void handleEvents(const sf::Event &event);
        void draw(sf::RenderWindow &window);
        bool isRendering() const { return rendering; }
        void setRendering(bool value) { rendering = value; }
        bool consumePreviewRequest() { return _previewRequested.exchange(false); }

    protected:
    private:
        struct SceneFile {
            std::string path;
            std::string label;
        };

        static constexpr std::size_t VISIBLE_SCENE_COUNT = 5;

        bool rendering{false};
        std::atomic<bool> _previewRequested{true};
        DisplayContext &_context;
        std::map<std::string, std::unique_ptr<IObject>> _objects;
        std::vector<SceneFile> _sceneFiles;
        std::size_t _selectedSceneIndex{0};
        std::size_t _chosenSceneIndex{0};
        std::size_t _scrollOffset{0};

        void createTexts();
        void createRectangles();
        void rebuildObjects();
        void refreshSceneListObjects();
        void getSceneFiles();
        void moveSelection(int offset);
        void chooseSelectedScene();
        void handleMouseWheelScrolled(const sf::Event &event);
        void handleMouseButtonPressed(const sf::Event &event);
        void handleKeyPressed(const sf::Event &event);
        bool isInsideSceneBox(const sf::Vector2f &position) const;
        bool isInsideRenderButton(const sf::Vector2f &position) const;
        std::size_t visibleSceneCount() const;
        std::string formatSceneName(const std::string &scenePath);
    };
}
