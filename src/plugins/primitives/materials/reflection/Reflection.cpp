/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Reflection
*/

#include "Reflection.hpp"
#include "math/Matrix.hpp"
#include <random>

namespace Raytracer::plugin {
    Reflection::Reflection(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    math::Vec3d Reflection::reflectDir(const math::Ray3d &in, const HitRecord &rec) const {
        const auto &d = in.direction;
        return (d - rec.normal * 2.0 * d.dot(rec.normal)).normalized();
    }

    ScatterResult Reflection::scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const {
        auto reflected = reflectDir(in, rec);

        if (_roughness > 0.0) {
            std::uniform_real_distribution<double> dist(-1.0, 1.0);
            math::Vec3d rand;
            do {
                rand = math::makeVec<double, 3>({dist(rng), dist(rng), dist(rng)});
            } while (rand.lengthSquared() >= 1.0);
            reflected = (reflected + rand * _roughness).normalized();
        }

        ScatterResult result;
        result.scattered = math::Ray3d(rec.origin(), reflected);
        result.attenuation = _inner ? _inner->color() : Color{255, 255, 255};
        result.didScatter = reflected.dot(rec.normal) > 0.0;
        return result;
    }

    Color Reflection::shadeClassic(const math::Ray3d &in,
                                    const HitRecord &rec,
                                    const IMaterial::PhongFunc &phong,
                                    const IMaterial::TraceFunc &trace) const {
        Color base = _inner ? _inner->shadeClassic(in, rec, phong, trace) : Color{0, 0, 0};
        Color reflection = trace(math::Ray3d(rec.origin(), reflectDir(in, rec)));
        double reflectivity = 1.0 - _roughness;
        return base * _roughness + reflection * reflectivity;
    }
} // namespace Raytracer::plugin
