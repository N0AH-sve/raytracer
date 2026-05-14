/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Plane
*/

#include "Plane.hpp"
#include <cmath>

namespace Raytracer::plugin {
    void Plane::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Plane>::bakeTransformation(matrix);
    }

    Plane::Plane(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Plane::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto idx = static_cast<std::size_t>(_axis);
        double denom = ray.direction.data[idx][0];
        if (std::abs(denom) < 1e-8)
            return false;
        double t = (_position - ray.origin.data[idx][0]) / denom;
        if (t <= tMin || t >= tMax)
            return false;
        rec.t = t;
        rec.point = ray.at(t).toVec3();
        math::Vec3d outwardNormal{};
        outwardNormal.data[idx][0] = 1.0;
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        std::size_t u_idx = (idx + 1) % 3;
        std::size_t v_idx = (idx + 2) % 3;
        rec.u = rec.point.data[u_idx][0];
        rec.v = rec.point.data[v_idx][0];
        return true;
    }
} // namespace Raytracer::plugin
