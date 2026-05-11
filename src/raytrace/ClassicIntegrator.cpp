/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ClassicIntegrator
*/

#include "raytrace/ClassicIntegrator.hpp"
#include "plugins/lights/ILight.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/IMaterial.hpp"

namespace Raytracer {

    Color ClassicIntegrator::integrate(const math::Ray3d &ray, const ObjectList &objects,
                                       const LightList &lights, int depth, std::mt19937 &) const {
        return shadeClassicRay(ray, objects, lights, depth);
    }

    Color ClassicIntegrator::evalPhong(const math::Vec3d &point, const math::Vec3d &normal,
                                       const Color &matColor, const math::Vec3d &viewDir,
                                       double shininess, const ObjectList &objects,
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

    Color ClassicIntegrator::shadeClassicRay(const math::Ray3d &ray, const ObjectList &objects,
                                              const LightList &lights, int depth) const {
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

} // namespace Raytracer
