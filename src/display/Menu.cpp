/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Menu
*/

#include "Menu.hpp"
#include <SFML/Graphics/Font.hpp>
#include "object/Text.hpp"
#include "object/Rectangle.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>
#include <filesystem>
#include <functional>
#include "exception/SFMLException.hpp"
#include <memory>
#include "utils/File.hpp"

namespace Raytracer::display {

    void Menu::createTexts() {
        const auto &[width, height] = _context.windowSize();

        _objects["raytracer"] = std::make_unique<Text>("Raytracer", sf::Vector2f{width * 0.37f, height * 0.02f}, Text::getSize({width, height}, 5), _context.font());
        _objects["04_render"] = std::make_unique<Text>("Render", sf::Vector2f{width * 0.45f, height * 0.80f}, Text::getSize({width, height}, 3), _context.font());
        refreshSceneListObjects();
    }

    void Menu::createRectangles() {
        const auto &[width, height] = _context.windowSize();

        std::unique_ptr<Rectangle> recRender = std::make_unique<Rectangle>(sf::Vector2f{width * 0.48f, height * 0.54f},
        sf::Vector2f{width * 0.45f, height * 0.19f}, sf::Color(50, 50, 50));
        recRender->setOutline(sf::Color::Red, 2);
        _objects["recRender"] = std::move(recRender);

        std::unique_ptr<Rectangle> renderButton = std::make_unique<Rectangle>(sf::Vector2f{width * 0.12f, height * 0.07f},
        sf::Vector2f{width * 0.44f, height * 0.80f}, sf::Color(70, 70, 70));
        renderButton->setOutline(sf::Color(200, 200, 200), 2);
        _objects["03_renderButton"] = std::move(renderButton);

        std::unique_ptr<Rectangle> sceneBox = std::make_unique<Rectangle>(sf::Vector2f{width * 0.34f, height * 0.52f},
        sf::Vector2f{width * 0.08f, height * 0.20f}, sf::Color(35, 35, 35, 230));
        sceneBox->setOutline(sf::Color(170, 170, 170), 2);
        _objects["00_sceneBox"] = std::move(sceneBox);

    }

    std::string Menu::formatSceneName(const std::string &scenePath) {
        std::string filename = std::filesystem::path(scenePath).filename().string();

        if (filename.size() > 25)
            filename = filename.substr(0, 22) + "...";
        return filename;
    }

    void Menu::getSceneFiles() {
        std::string scenesDir = "./scenes";

        if (!std::filesystem::exists(scenesDir) || !std::filesystem::is_directory(scenesDir))
            throw exception::SFMLException("Scenes directory not found: " + scenesDir);
        _sceneFiles.clear();
        _sceneFiles.push_back({_context.currentScene(), formatSceneName(_context.currentScene())});
        for (const auto &entry : std::filesystem::directory_iterator(scenesDir)) {
            if (!entry.is_regular_file() || entry.path().extension() != ".cfg")
                continue;
            if (formatSceneName(entry.path().string()) == formatSceneName(_context.currentScene()))
                continue;
            try {
                utils::File file(entry.path().string());
            } catch (const std::exception &) {
                continue;
            }
            _sceneFiles.push_back({entry.path().string(), formatSceneName(entry.path().string())});
        }
        _selectedSceneIndex = 0;
        _chosenSceneIndex = 0;
        for (std::size_t i = 0; i < _sceneFiles.size(); ++i) {
            if (_sceneFiles[i].path == _context.currentScene()) {
                _selectedSceneIndex = i;
                _chosenSceneIndex = i;
                break;
            }
        }
        _scrollOffset = std::min(_selectedSceneIndex, _sceneFiles.size() > VISIBLE_SCENE_COUNT ? _sceneFiles.size() - VISIBLE_SCENE_COUNT : 0);
    }

    Menu::Menu(DisplayContext &context) : _context(context) {
        getSceneFiles();
        rebuildObjects();
    }

    void Menu::rebuildObjects() {
        _objects.clear();
        createRectangles();
        createTexts();
    }

    std::size_t Menu::visibleSceneCount() const {
        if (_sceneFiles.size() <= _scrollOffset)
            return 0;
        return std::min(VISIBLE_SCENE_COUNT, _sceneFiles.size() - _scrollOffset);
    }

    void Menu::refreshSceneListObjects() {
        const auto &[width, height] = _context.windowSize();
        const auto rowHeight = height * 0.09f;
        const auto visibleCount = visibleSceneCount();

        _objects.erase("01_chosenScene");
        _objects.erase("02_iteratorScene");
        for (std::size_t i = 0; i < VISIBLE_SCENE_COUNT; ++i)
            _objects.erase("sceneFile" + std::to_string(i));

        if (_chosenSceneIndex >= _scrollOffset && _chosenSceneIndex < _scrollOffset + visibleCount) {
            auto chosenScene = std::make_unique<Rectangle>(sf::Vector2f{width * 0.30f, height * 0.075f},
                sf::Vector2f{width * 0.10f, height * 0.235f + rowHeight * (_chosenSceneIndex - _scrollOffset)},
                sf::Color(130, 50, 50, 210));
            _objects["01_chosenScene"] = std::move(chosenScene);
        }
        if (_selectedSceneIndex >= _scrollOffset && _selectedSceneIndex < _scrollOffset + visibleCount) {
            auto iteratorScene = std::make_unique<Rectangle>(sf::Vector2f{width * 0.30f, height * 0.075f},
                sf::Vector2f{width * 0.10f, height * 0.235f + rowHeight * (_selectedSceneIndex - _scrollOffset)},
                sf::Color(0, 0, 0, 0));
            iteratorScene->setOutline(sf::Color(235, 220, 120), 2);
            _objects["02_iteratorScene"] = std::move(iteratorScene);
        }
        for (std::size_t i = 0; i < visibleCount; ++i) {
            const auto sceneIndex = _scrollOffset + i;
            _objects["sceneFile" + std::to_string(i)] = std::make_unique<Text>(_sceneFiles[sceneIndex].label,
                sf::Vector2f{width * 0.10f, height * 0.235f + rowHeight * i},
                Text::getSize({width, height}, 2), _context.font());
        }
    }

    void Menu::moveSelection(int offset) {
        if (_sceneFiles.empty())
            return;
        const auto lastIndex = static_cast<int>(_sceneFiles.size() - 1);
        const auto nextIndex = std::clamp(static_cast<int>(_selectedSceneIndex) + offset, 0, lastIndex);

        _selectedSceneIndex = static_cast<std::size_t>(nextIndex);
        if (_selectedSceneIndex < _scrollOffset)
            _scrollOffset = _selectedSceneIndex;
        if (_selectedSceneIndex >= _scrollOffset + VISIBLE_SCENE_COUNT)
            _scrollOffset = _selectedSceneIndex - VISIBLE_SCENE_COUNT + 1;
        refreshSceneListObjects();
    }

    void Menu::chooseSelectedScene() {
        if (_sceneFiles.empty())
            return;
        _chosenSceneIndex = _selectedSceneIndex;
        _context.setCurrentScene(_sceneFiles[_selectedSceneIndex].path);
        _previewRequested = true;
        refreshSceneListObjects();
    }

    bool Menu::isInsideSceneBox(const sf::Vector2f &position) const {
        const auto &[width, height] = _context.windowSize();

        return position.x >= width * 0.08f && position.x <= width * 0.42f &&
               position.y >= height * 0.20f && position.y <= height * 0.72f;
    }

    bool Menu::isInsideRenderButton(const sf::Vector2f &position) const {
        const auto &[width, height] = _context.windowSize();

        return position.x >= width * 0.45f && position.x <= width * 0.55f &&
               position.y >= height * 0.80f && position.y <= height * 0.99f;
    }

    void Menu::handleMouseWheelScrolled(const sf::Event &event) {
        if (isInsideSceneBox({static_cast<float>(event.mouseWheelScroll.x), static_cast<float>(event.mouseWheelScroll.y)}))
            moveSelection(event.mouseWheelScroll.delta < 0 ? 1 : -1);
    }

    void Menu::handleMouseButtonPressed(const sf::Event &event) {
        if (event.mouseButton.button != sf::Mouse::Left)
            return;

        if (isInsideSceneBox({static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)})) {
            const auto &height = _context.windowSize().second;
            const auto rowHeight = height * 0.09f;
            const auto clickedRow = static_cast<std::size_t>((event.mouseButton.y - height * 0.235f) / rowHeight);

            if (clickedRow < visibleSceneCount()) {
                _selectedSceneIndex = _scrollOffset + clickedRow;
                chooseSelectedScene();
            }
            return;
        }
        if (isInsideRenderButton({static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)})) {
            chooseSelectedScene();
            rendering = true;
        }
    }

    void Menu::handleKeyPressed(const sf::Event &event) {
        const std::map<sf::Keyboard::Key, std::function<void()>> keyHandlers = {
            {sf::Keyboard::Enter, [this]() { chooseSelectedScene(); }},
            {sf::Keyboard::Down, [this]() { moveSelection(1); }},
            {sf::Keyboard::Up, [this]() { moveSelection(-1); }},
        };
        const auto it = keyHandlers.find(event.key.code);

        if (it != keyHandlers.end())
            it->second();
    }

    void Menu::handleEvents(const sf::Event &event) {
        const std::map<sf::Event::EventType, std::function<void()>> eventHandlers = {
            {sf::Event::MouseWheelScrolled, [this, &event]() { handleMouseWheelScrolled(event); }},
            {sf::Event::MouseButtonPressed, [this, &event]() { handleMouseButtonPressed(event); }},
            {sf::Event::KeyPressed, [this, &event]() { handleKeyPressed(event); }},
        };
        const auto it = eventHandlers.find(event.type);

        if (it != eventHandlers.end())
            it->second();
    }

    void Menu::draw(sf::RenderWindow &window) {
        for (const auto &object : _objects) {
            object.second->draw(window);
        }
    }
}
