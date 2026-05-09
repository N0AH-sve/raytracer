//
// Created by noah on 07/05/2026.
//

#include "Triangle.hpp"
#include <cmath>

namespace Raytracer::plugin {
    Triangle::Triangle(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Triangle::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        return ATriangle::hit(ray, tMin, tMax, rec);
    }
} // namespace Raytracer::plugin
