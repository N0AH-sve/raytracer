/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Camera
*/

#include "Camera.hpp"
#include "plugins/lights/ILight.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/IMaterial.hpp"
#include "plugins/primitives/transformations/ITransformation.hpp"
#include "raytrace/HitRecord.hpp"
#include "plugins/camera/OriginPOV.hpp"
#include "plugins/camera/Screen.hpp"
#include "raytrace/BVHAccelerator.hpp"
#include <cmath>
#include <numbers>

namespace Raytracer {
    Camera::Camera(plugin::OriginPOV &origin, plugin::Screen &screen, const BVHAccelerator &accel, const LightList &lights)
        : _origin(origin), _screen(screen), _accelerator(accel), _lights(lights) {}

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

    void Camera::prepareFrame() const {
        auto [width, height] = resolution();
        _frame.width = width;
        _frame.height = height;
        _frame.aspect = static_cast<double>(width) / static_cast<double>(height);
        _frame.tanHalfFov = std::tan(fov() * std::numbers::pi_v<double> / 360.0);

        auto camPos = origin().pos();
        auto screenPos = screen().pos();

        _frame.w = (camPos - screenPos).normalized();
        auto worldUp = math::makeVec<double, 3>({0.0, 0.0, 1.0});
        _frame.u = worldUp.cross(_frame.w).normalized();
        _frame.v = _frame.w.cross(_frame.u);

        auto rot = rotation();
        constexpr double toRad = std::numbers::pi_v<double> / 180.0;
        auto R = math::makeRotation(rot.data[0][0] * toRad, rot.data[1][0] * toRad, rot.data[2][0] * toRad);
        _frame.u = (R * _frame.u).normalized();
        _frame.v = (R * _frame.v).normalized();
        _frame.w = (R * _frame.w).normalized();

        _frame.origin = math::makePoint<double, 3>({camPos.data[0][0], camPos.data[1][0], camPos.data[2][0]});
    }

    math::Ray3d Camera::buildRay(double x, double y) const {
        double s = (2.0 * x / _frame.width - 1.0) * _frame.aspect * _frame.tanHalfFov;
        double t = (1.0 - 2.0 * y / _frame.height) * _frame.tanHalfFov;
        auto dir = ((-_frame.w) + _frame.u * s + _frame.v * t).normalized();
        return math::Ray3d(_frame.origin, dir);
    }

    Color Camera::computePixel(int x, int y, std::mt19937 &rng) const {
        if (!_integrator)
            throw std::runtime_error("No integrator set for the camera.");
        if (_samplesPerPixel > 1) {
            std::uniform_real_distribution<double> jitter(0.0, 1.0);
            double r = 0, g = 0, b = 0;
            for (int s = 0; s < _samplesPerPixel; ++s) {
                auto c = _integrator->integrate(buildRay(x + jitter(rng), y + jitter(rng)),
                                                _accelerator, _lights, _maxDepth, rng);
                r += c.r();
                g += c.g();
                b += c.b();
            }
            return Color{static_cast<uint8_t>(r / _samplesPerPixel),
                         static_cast<uint8_t>(g / _samplesPerPixel),
                         static_cast<uint8_t>(b / _samplesPerPixel)};
        }
        return _integrator->integrate(buildRay(x + 0.5, y + 0.5), _accelerator, _lights, _maxDepth, rng);
    }
} // namespace Raytracer
