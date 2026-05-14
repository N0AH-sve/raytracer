/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Transparent
*/

#include "Transparent.hpp"

namespace Raytracer::plugin {

    Transparent::Transparent(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    ScatterResult Transparent::scatter(const math::Ray3d &in, const HitRecord &rec,
                                       std::mt19937 &) const {
        ScatterResult result;
        result.scattered = math::Ray3d(rec.origin(), in.direction);
        result.attenuation = _inner ? _inner->color() : Color{255, 255, 255};
        result.didScatter = true;
        return result;
    }

    Color Transparent::shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                                     const PhongFunc &phong, const TraceFunc &trace) const {
        Color surface = _inner ? _inner->shadeClassic(in, rec, phong, trace) : Color{0, 0, 0};
        Color through = trace(math::Ray3d(rec.origin(), in.direction));
        Color tint = _inner ? _inner->color() : Color{255, 255, 255};
        return surface * _opacity + through * tint * (1.0 - _opacity);
    }

} // namespace Raytracer::plugin
