/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

namespace Raytracer {
    Camera::Camera(plugin::OriginPOV &origin, plugin::Screen &screen) : _origin(origin), _screen(screen) {}

    const plugin::OriginPOV &Camera::origin() const {
        return _origin.get();
    }

    const plugin::Screen &Camera::screen() const {
        return _screen.get();
    }

    std::pair<int, int> Camera::resolution() const {
        return screen().resolution();
    }

    math::Matrix<double, 3, 1> Camera::rotation() const {
        return screen().rotation();
    }

    double Camera::fov() const {
        return screen().fov();
    }

    Color Camera::rayAt(int x, int y, const ObjectList &objects) const {

        return Color{255, 0, 0};
    }

    const std::vector<Color> Camera::compute(const ObjectList &objects) const {
        std::vector<Color> pixels;

        auto [width, height] = resolution();
        for (std::size_t y = 0; y < height; ++y) {
            for (std::size_t x = 0; x < width; ++x) {
                pixels.push_back(rayAt(x, y, objects));
            }
        }
        return pixels;
    }
} // namespace Raytracer