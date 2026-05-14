/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Refraction
*/

#include "Refraction.hpp"
#include <cmath>
#include <random>

namespace Raytracer::plugin {

    double Refraction::schlick(double cosTheta, double ior) {
        double r0 = (1.0 - ior) / (1.0 + ior);
        r0 = r0 * r0;
        return r0 + (1.0 - r0) * std::pow(1.0 - cosTheta, 5.0);
    }

    math::Vec3d Refraction::reflect(const math::Vec3d &d, const math::Vec3d &n) {
        return (d - n * (2.0 * d.dot(n))).normalized();
    }

    math::Vec3d Refraction::refract(const math::Vec3d &d, const math::Vec3d &n, double etaRatio) {
        double cosTheta = std::min(-d.dot(n), 1.0);
        auto rPerp = (d + n * cosTheta) * etaRatio;
        auto rParallel = n * (-std::sqrt(std::abs(1.0 - rPerp.dot(rPerp))));
        return (rPerp + rParallel).normalized();
    }

    Refraction::Refraction(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    ScatterResult Refraction::scatter(const math::Ray3d &in, const HitRecord &rec,
                                       std::mt19937 &rng) const {
        double etaRatio = rec.frontFace ? 1.0 / _ior : _ior;
        auto d = in.direction.normalized();
        double cosTheta = std::min(-d.dot(rec.normal), 1.0);
        double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

        bool totalInternalReflection = etaRatio * sinTheta > 1.0;
        double fresnel = schlick(cosTheta, _ior);
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        ScatterResult result;
        result.attenuation = _inner ? _inner->color() : Color{255, 255, 255};
        result.didScatter = true;

        if (totalInternalReflection || dist(rng) < fresnel)
            result.scattered = math::Ray3d(rec.origin(), reflect(d, rec.normal));
        else
            result.scattered = math::Ray3d(rec.origin(), refract(d, rec.normal, etaRatio));

        return result;
    }

    Color Refraction::shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                                     const PhongFunc &, const TraceFunc &trace) const {
        double etaRatio = rec.frontFace ? 1.0 / _ior : _ior;
        auto d = in.direction.normalized();
        double cosTheta = std::min(-d.dot(rec.normal), 1.0);
        double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

        Color tint = _inner ? _inner->color() : Color{255, 255, 255};
        Color reflected = trace(math::Ray3d(rec.origin(), reflect(d, rec.normal)));

        if (etaRatio * sinTheta > 1.0)
            return reflected * tint;

        double fresnel = schlick(cosTheta, _ior);
        Color refracted = trace(math::Ray3d(rec.origin(), refract(d, rec.normal, etaRatio))) * tint;

        return reflected * fresnel + refracted * (1.0 - fresnel);
    }

} // namespace Raytracer::plugin
