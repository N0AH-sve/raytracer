//
// Created by noah on 07/05/2026.
//

#include "Triangle.hpp"
#include <cmath>

namespace Raytracer::plugin {

    void Triangle::bakeTransformation(const TransformMatrix &matrix) {
        _Apoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Apoint.at(0, 0), _Apoint.at(1, 0), _Apoint.at(2, 0)}))
                      .toVec3();
        _Bpoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Bpoint.at(0, 0), _Bpoint.at(1, 0), _Bpoint.at(2, 0)}))
                      .toVec3();
        _Cpoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Cpoint.at(0, 0), _Cpoint.at(1, 0), _Cpoint.at(2, 0)}))
                      .toVec3();
    }

    Triangle::Triangle(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Triangle::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        return ATriangle::hit(ray, tMin, tMax, rec);
    }
} // namespace Raytracer::plugin
