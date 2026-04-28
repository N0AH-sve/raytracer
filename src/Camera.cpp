/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

namespace Raytracer {
    Camera::Camera(const plugin::OriginPOV &origin, const plugin::Screen &screen) : _origin(origin), _screen(screen) {}

    const plugin::OriginPOV &Camera::origin() const {
        return _origin;
    }

    const plugin::Screen &Camera::screen() const {
        return _screen;
    }

    std::pair<int, int> Camera::resolution() const {
        return _screen.resolution();
    }

    math::Matrix<double, 3, 1> Camera::rotation() const {
        return _screen.rotation();
    }

    double Camera::fov() const {
        return _screen.fov();
    }

    Color Camera::rayAt(int x, int y, const ObjectList &objects) const {

        return Color{255, 0, 0};
    }

} // namespace Raytracer