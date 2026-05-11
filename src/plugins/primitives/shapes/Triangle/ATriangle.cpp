//
// Created by noah on 09/05/2026.
//

#include "ATriangle.hpp"

namespace Raytracer::plugin {

    bool ATriangle::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        const auto &vertexA = _Apoint;
        const auto &vertexB = _Bpoint;
        const auto &vertexC = _Cpoint;

        math::Vec3d edge1 = vertexB - vertexA;
        math::Vec3d edge2 = vertexC - vertexA;
        math::Vec3d pvec = ray.direction.cross(edge2);
        double det = edge1.dot(pvec);
        if (std::abs(det) < 1e-8)
            return false;
        double invDet = 1.0 / det;
        math::Vec3d tvec = ray.origin.toVec3() - vertexA;
        double u = tvec.dot(pvec) * invDet;
        if (u < 0.0 || u > 1.0)
            return false;
        math::Vec3d qvec = tvec.cross(edge1);
        double v = ray.direction.dot(qvec) * invDet;
        if (v < 0.0 || u + v > 1.0)
            return false;
        double t = edge2.dot(qvec) * invDet;
        if (t <= tMin || t >= tMax)
            return false;
        rec.t = t;
        rec.point = ray.at(t).toVec3();
        math::Vec3d outwardNormal = edge1.cross(edge2).normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        return true;
    }

} // namespace Raytracer::plugin