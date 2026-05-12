/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cylinder
*/

#include "Cylinder.hpp"
#include "math/Ray.hpp"

namespace Raytracer::plugin {
    void Cylinder::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Cylinder>::bakeTransformation(matrix);
        double scaleX = std::sqrt(matrix.at(0, 0) * matrix.at(0, 0) + matrix.at(1, 0) * matrix.at(1, 0) +
                                  matrix.at(2, 0) * matrix.at(2, 0));
        double scaleY = std::sqrt(matrix.at(0, 1) * matrix.at(0, 1) + matrix.at(1, 1) * matrix.at(1, 1) +
                                  matrix.at(2, 1) * matrix.at(2, 1));

        _radius *= scaleX;
        _height *= scaleY;
    }

    Cylinder::Cylinder(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Cylinder::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        auto oc = ray.origin.toVec3() - pos();
        auto dir_x = ray.direction.data[0][0];
        auto dir_y = ray.direction.data[1][0];
        auto dir_z = ray.direction.data[2][0];
        auto pos_x = oc.data[0][0];
        auto pos_y = oc.data[1][0];
        auto pos_z = oc.data[2][0];

        auto a = dir_x * dir_x + dir_z * dir_z;
        auto b = 2.0 * (pos_x * dir_x + pos_z * dir_z);
        auto c = pos_x * pos_x + pos_z * pos_z - _radius * _radius;
        auto discriminant = b * b - 4.0 * a * c;

        if (std::abs(a) < 0.001 || discriminant < 0.0)
            return false;

        auto sqrtD = std::sqrt(discriminant);
        auto t1 = (-b - sqrtD) / (2.0 * a);
        auto t2 = (-b + sqrtD) / (2.0 * a);

        auto inRange = [&](double t) {
            if (t <= tMin || t >= tMax)
                return false;
            double y = pos_y + t * dir_y;
            return y >= 0.0 && y <= _height;
        };

        double t = -1.0;
        if (inRange(t1))
            t = t1;
        else if (inRange(t2))
            t = t2;
        else
            return false;

        rec.t = t;
        rec.point = ray.at(t).toVec3();
        auto local = rec.point - pos();
        auto outwardNormal = math::makeVec<double, 3>({local.data[0][0], 0.0, local.data[2][0]}).normalized();
        rec.frontFace = ray.direction.dot(outwardNormal) < 0.0;
        rec.normal = rec.frontFace ? outwardNormal : -outwardNormal;
        return true;
    }

    std::optional<AABB> Cylinder::boundingBox() const {
        auto p = pos();
        auto r = math::makeVec<double, 3>({_radius, 0.0, _radius});
        math::Vec3d minPt = p - r;
        math::Vec3d maxPt = p + r;
        maxPt.data[1][0] = p.data[1][0] + _height;
        return AABB{minPt, maxPt};
    }

} // namespace Raytracer::plugin