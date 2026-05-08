/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** PathIntegrator
*/

#include "raytrace/PathIntegrator.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/IMaterial.hpp"

namespace Raytracer {

    Color PathIntegrator::integrate(const math::Ray3d &ray, const ObjectList &objects,
                                    const LightList &lights, int depth, std::mt19937 &rng) const {
        return traceRay(ray, objects, depth, rng);
    }

    Color PathIntegrator::traceRay(const math::Ray3d &ray, const ObjectList &objects, int depth,
                                    std::mt19937 &rng) const {
        if (depth == 0)
            return Color{0, 0, 0};
        auto hit = intersect(ray, objects);
        if (!hit)
            return _backgroundColor;
        const auto *mat = hit->object->material();
        if (!mat)
            return Color{0, 0, 0};
        auto result = mat->scatter(ray, *hit, rng);
        if (!result.didScatter)
            return result.emitted;
        return result.emitted + result.attenuation * traceRay(result.scattered, objects, depth - 1, rng);
    }

} // namespace Raytracer
