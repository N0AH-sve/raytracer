/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ADecorator
*/

#pragma once
#include "IMaterial.hpp"
#include <memory>

namespace Raytracer::plugin {
    class ADecorator : public IMaterial {
    public:
        ADecorator() = default;
        virtual ~ADecorator() = default;

        void setInner(std::unique_ptr<IMaterial> inner) { _inner = std::move(inner); }

        Color color() const override { return _inner ? _inner->color() : Color{0, 0, 0}; }
        ScatterResult scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const override {
            return _inner ? _inner->scatter(in, rec, rng) : ScatterResult{};
        }
        Color shadeClassic(const math::Ray3d &in,
                           const HitRecord &rec,
                           const PhongFunc &phong,
                           const TraceFunc &trace) const override {
            return _inner ? _inner->shadeClassic(in, rec, phong, trace) : Color{0, 0, 0};
        }

    protected:
        std::unique_ptr<IMaterial> _inner;
    };
} // namespace Raytracer::plugin
