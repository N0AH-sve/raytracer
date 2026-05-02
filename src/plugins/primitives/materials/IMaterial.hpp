/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** IMaterial
*/

#pragma once
#include "IObject.hpp"
#include "raytrace/HitRecord.hpp"
#include "raytrace/ScatterResult.hpp"
#include "utils/Color.hpp"
#include <random>

namespace Raytracer::plugin {
    class IMaterial : public IObject {
    public:
        IMaterial() = default;
        virtual ~IMaterial() = default;

        virtual Color color() const = 0;
        virtual ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const { return ScatterResult{}; }
        virtual Color emitted() const { return Color{0, 0, 0}; }
    };
} // namespace Raytracer::plugin