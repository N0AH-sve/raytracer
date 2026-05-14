/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Perlin
*/

#include "Perlin.hpp"

namespace Raytracer::plugin {

    Perlin::Perlin(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    Color Perlin::sample(const math::Vec3d &point) const {
        double x = point.data[0][0] * _scale;
        double y = point.data[1][0] * _scale;
        double z = point.data[2][0] * _scale;

        double t;
        if (_turbulence) {
            t = _noise.turbulence(x, y, z, _octaves, _persistence, _lacunarity);
        } else {
            t = _noise.fbm(x, y, z, _octaves, _persistence, _lacunarity) * 0.5 + 0.5;
        }

        return _color1 * (1.0 - t) + _color2 * t;
    }

    ScatterResult Perlin::scatter(const math::Ray3d &in, const HitRecord &rec,
                                  std::mt19937 &rng) const {
        std::uniform_real_distribution<double> dist(-1.0, 1.0);
        math::Vec3d rand;
        do {
            rand = math::makeVec<double, 3>({dist(rng), dist(rng), dist(rng)});
        } while (rand.lengthSquared() >= 1.0);

        auto scatterDir = rec.normal + rand.normalized();
        if (scatterDir.length() < 1e-8)
            scatterDir = rec.normal;

        ScatterResult result;
        result.scattered = math::Ray3d(rec.origin(), scatterDir.normalized());
        result.attenuation = sample(rec.point);
        result.didScatter = true;
        return result;
    }

    Color Perlin::shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                               const PhongFunc &phong, const TraceFunc &) const {
        return phong(rec.point, rec.normal, sample(rec.point), (-in.direction).normalized(), 0.0);
    }

} // namespace Raytracer::plugin
