/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cylinder
*/

#include "Cylinder.hpp"
#include "math/Ray.hpp"

namespace Raytracer::plugin {
    Cylinder::Cylinder(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            auto it = _setters.find(param.name);
            if (it != _setters.end()) {
                it->second(param);
            }
        }
    }

    bool Cylinder::isValidHit(double t, double pos_y, double dir_y) const {
        if (t < 0.001)
            return false;
        double y = pos_y + t * dir_y;
        return y >= 0.0 && y <= _height;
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

    double Cylinder::hit(const math::Ray3d &ray) const {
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

        if (std::abs(a) < 0.001)
            return -1.0;
        if (discriminant < 0.0)
            return -1.0;

        auto sqrtDiscriminant = std::sqrt(discriminant);
        auto t1 = (-b - sqrtDiscriminant) / (2.0 * a);
        auto t2 = (-b + sqrtDiscriminant) / (2.0 * a);
        if (isValidHit(t1, pos_y, dir_y))
            return t1;
        if (isValidHit(t2, pos_y, dir_y))
            return t2;
        return -1.0;
    }

    math::Ray3d Cylinder::getNormal(math::Ray3d &ray) const {
        auto t = hit(ray);
        if (t < 0.0)
            throw std::runtime_error("Cylinder::getNormal: no hit");

        auto hit_x = ray.direction.data[0][0] * t + ray.origin.data[0][0];
        auto hit_y = ray.direction.data[1][0] * t + ray.origin.data[1][0];
        auto hit_z = ray.direction.data[2][0] * t + ray.origin.data[2][0];
        auto hitPoint = math::makePoint<double, 3>({hit_x, hit_y, hit_z});

        auto local = hitPoint.toVec3() - pos();
        auto normalVec = math::makeVec<double, 3>({local.data[0][0], 0.0, local.data[2][0]}).normalized();
        return math::Ray3d(hitPoint, normalVec);
    }
} // namespace Raytracer::plugin