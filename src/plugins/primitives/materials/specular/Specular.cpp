/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Specular
*/

#include "Specular.hpp"

namespace Raytracer::plugin {
    Specular::Specular(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    Color Specular::shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                                  const IMaterial::PhongFunc &phong,
                                  const IMaterial::TraceFunc &trace) const {
        IMaterial::PhongFunc specularPhong =
            [&](const math::Vec3d &p, const math::Vec3d &n, const Color &c, const math::Vec3d &v, double) {
                return phong(p, n, c, v, _shininess);
            };
        return _inner ? _inner->shadeClassic(in, rec, specularPhong, trace) : Color{0, 0, 0};
    }
} // namespace Raytracer::plugin
