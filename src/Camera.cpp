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

    math::Ray3d Camera::buildRay(double x, double y) const {
        auto [width, height] = resolution();
        double aspect = static_cast<double>(width) / static_cast<double>(height);
        double tanHalfFov = std::tan(fov() * std::numbers::pi_v<double> / 360.0);

        auto camPos = origin().pos();
        auto screenPos = screen().pos();

        auto w = (camPos - screenPos).normalized();
        auto worldUp = math::makeVec<double, 3>({0.0, 0.0, 1.0});
        auto u = worldUp.cross(w).normalized();
        auto v = w.cross(u);

        auto rot = rotation();
        constexpr double toRad = std::numbers::pi_v<double> / 180.0;
        auto R = math::makeRotation(rot.data[0][0] * toRad, rot.data[1][0] * toRad, rot.data[2][0] * toRad);
        u = (R * u).normalized();
        v = (R * v).normalized();
        w = (R * w).normalized();

        double s = (2.0 * x / width - 1.0) * aspect * tanHalfFov;
        double t = (1.0 - 2.0 * y / height) * tanHalfFov;

        auto orig = math::makePoint<double, 3>({camPos.data[0][0], camPos.data[1][0], camPos.data[2][0]});
        auto dir = ((-w) + u * s + v * t).normalized();
        return math::Ray3d(orig, dir);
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

    bool Camera::inShadow(const math::Vec3d &point, const math::Vec3d &lightPos, const ObjectList &objects) const {
        auto dir = lightPos - point;
        double distToLight = dir.length();
        auto orig = math::makePoint<double, 3>({point.data[0][0], point.data[1][0], point.data[2][0]});
        math::Ray3d shadowRay(orig, dir.normalized());

        for (auto *obj : objects) {
            auto *sceneObj = dynamic_cast<plugin::SceneObject *>(obj);
            if (!sceneObj || !sceneObj->shape())
                continue;
            HitRecord rec;
            if (sceneObj->shape()->hit(shadowRay, 0.001, distToLight - 0.001, rec))
                return true;
        }
        return false;
    }

    Color Camera::evalPhong(const math::Vec3d &point,
                            const math::Vec3d &normal,
                            const Color &matColor,
                            const ObjectList &objects,
                            const LightList &lights) const {
        Color result{0, 0, 0};
        for (auto *lightObj : lights) {
            auto *light = dynamic_cast<plugin::ILight *>(lightObj);
            if (!light)
                continue;
            if (light->castsShadows() && inShadow(point, light->pos(), objects))
                continue;
            result = result + light->computeLight(point, normal, matColor);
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
            [&](const math::Vec3d &point, const math::Vec3d &normal, const Color &matColor) {
                return evalPhong(point, normal, matColor, objects, lights);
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
