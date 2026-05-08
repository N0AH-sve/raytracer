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
#include "raytrace/HitRecord.hpp"
#include <cmath>
#include <limits>
#include <numbers>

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

    std::optional<HitRecord> Camera::intersect(const math::Ray3d &ray, const ObjectList &objects) const {
        HitRecord closest;
        double tMax = std::numeric_limits<double>::infinity();
        bool hitAnything = false;

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            HitRecord tempRec;
            if (sceneObj->shape()->hit(ray, 0.001, tMax, tempRec)) {
                hitAnything = true;
                tMax = tempRec.t;
                tempRec.object = sceneObj;
                closest = tempRec;
            }
        }
        return hitAnything ? std::optional<HitRecord>{closest} : std::nullopt;
    }

    bool Camera::inShadow(const math::Vec3d &point, const math::Vec3d &dir, double distance,
                          const ObjectList &objects) const {
        auto orig = math::makePoint<double, 3>({point.data[0][0], point.data[1][0], point.data[2][0]});
        math::Ray3d shadowRay(orig, dir);

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            HitRecord rec;
            if (sceneObj->shape()->hit(shadowRay, 0.001, distance - 0.001, rec))
                return true;
        }
        return false;
    }

    Color Camera::evalPhong(const math::Vec3d &point,
                            const math::Vec3d &normal,
                            const Color &matColor,
                            const math::Vec3d &viewDir,
                            double shininess,
                            const ObjectList &objects,
                            const LightList &lights) const {
        plugin::ILight::ShadowFn shadowFn = [&](const math::Vec3d &dir, double dist) {
            return inShadow(point, dir, dist, objects);
        };
        Color result{0, 0, 0};
        for (auto *lightObj : lights) {
            auto *light = dynamic_cast<plugin::ILight *>(lightObj);
            if (light)
                result = result + light->evaluate(point, normal, matColor, viewDir, shininess, shadowFn);
        }
        return result;
    }

    Color Camera::shadeClassicRay(const math::Ray3d &ray,
                                  const ObjectList &objects,
                                  const LightList &lights,
                                  int depth) const {
        if (depth == 0)
            return Color{0, 0, 0};
        auto hit = intersect(ray, objects);
        if (!hit)
            return Color{0, 0, 0};
        const auto *mat = hit->object->material();
        if (!mat)
            return Color{0, 0, 0};

        plugin::IMaterial::PhongFunc phong =
            [&](const math::Vec3d &point, const math::Vec3d &normal, const Color &matColor,
                const math::Vec3d &viewDir, double shininess) {
                return evalPhong(point, normal, matColor, viewDir, shininess, objects, lights);
            };
        plugin::IMaterial::TraceFunc trace = [&](const math::Ray3d &r) {
            return shadeClassicRay(r, objects, lights, depth - 1);
        };
        return mat->shadeClassic(ray, *hit, phong, trace);
    }

    Color Camera::traceRay(const math::Ray3d &ray, const ObjectList &objects, int depth) const {
        if (depth == 0)
            return Color{0, 0, 0};
        auto hit = intersect(ray, objects);
        if (!hit)
            return _backgroundColor;
        const auto *mat = hit->object->material();
        if (!mat)
            return Color{0, 0, 0};
        auto result = mat->scatter(ray, *hit, _rng);
        if (!result.didScatter)
            return result.emitted;
        return result.emitted + result.attenuation * traceRay(result.scattered, objects, depth - 1);
    }

    Color Camera::rayAt(int x, int y, const ObjectList &objects, const LightList &lights) const {
        if (_mode == RenderMode::PathTrace) {
            std::uniform_real_distribution<double> jitter(0.0, 1.0);
            return traceRay(buildRay(x + jitter(_rng), y + jitter(_rng)), objects, _maxDepth);
        }
        return shadeClassicRay(buildRay(x + 0.5, y + 0.5), objects, lights, _maxDepth);
    }

    const std::vector<Color> Camera::compute(const ObjectList &objects, const LightList &lights) const {
        prepareFrame();
        auto [width, height] = resolution();
        std::vector<Color> pixels(static_cast<std::size_t>(width * height));

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (_mode == RenderMode::PathTrace) {
                    double r = 0, g = 0, b = 0;
                    for (int s = 0; s < _samplesPerPixel; ++s) {
                        auto c = rayAt(x, y, objects, lights);
                        r += c.r();
                        g += c.g();
                        b += c.b();
                    }
                    pixels[y * width + x] = Color{static_cast<uint8_t>(r / _samplesPerPixel),
                                                  static_cast<uint8_t>(g / _samplesPerPixel),
                                                  static_cast<uint8_t>(b / _samplesPerPixel)};
                } else {
                    pixels[y * width + x] = rayAt(x, y, objects, lights);
                }
            }
        }
        return pixels;
    }

    void Camera::render(const ObjectList &objects, const LightList &lights) const {
        auto pixels = compute(objects, lights);
        auto [width, height] = resolution();

        if (!_renderer.createPPM(pixels, width, height)) {
            throw exception::FailedRender("Failed to render the scene.");
        }
    }
} // namespace Raytracer
