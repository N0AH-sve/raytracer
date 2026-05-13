/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IMaterial
*/

#pragma once
#include "IObject.hpp"
#include "math/Ray.hpp"
#include "raytrace/HitRecord.hpp"
#include "raytrace/ScatterResult.hpp"
#include "utils/Color.hpp"
#include <functional>
#include <random>

namespace Raytracer::plugin {
    class IMaterial : public IObject {
    public:
        using PhongFunc = std::function<Color(const math::Vec3d &, const math::Vec3d &, const Color &, const math::Vec3d &, double)>;
        using TraceFunc = std::function<Color(const math::Ray3d &)>;

        IMaterial() = default;
        virtual ~IMaterial() = default;

        virtual Color color() const = 0;
        virtual ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const {
            return ScatterResult{};
        }
        virtual Color shadeClassic(const math::Ray3d &in,
                                   const HitRecord &rec,
                                   const PhongFunc &phong,
                                   const TraceFunc &trace) const {
            return Color{0, 0, 0};
        }
        virtual Color emitted() const { return Color{0, 0, 0}; }
        virtual double castsShadow() const { return 1.0; }
    };
} // namespace Raytracer::plugin