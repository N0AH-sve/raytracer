//
// Created by noah on 04/05/2026.
//

#include "Torus.hpp"

#include "plugins/primitives/shapes/Sphere/Sphere.hpp"

void solveQuartic(double a, double b, double c, double d, double e) {

    double A = b / a;
    double B = c / a;
    double C = d / a;
    double D = e / a;
    double x = 0;
    double t = x - (b / 4 * a);
    double r = 0.0;
    double q = 0.0;
}

namespace Raytracer::plugin {
    Torus::Torus(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    bool Torus::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        // math::Vec3d oc = ray.origin.toVec3() - pos();
        // auto a = ray.direction.dot(ray.direction);
        // auto b = 2.0 * oc.dot(ray.direction);
        // auto c = oc.dot(oc) - (_radius + _cylinderRadius) * (_radius + _cylinderRadius);
        // auto discriminant = b * b - 4.0 * a * c;
        // if (discriminant < 0.0 || a == 0.0)
        //     return false;

        auto OX = ray.origin.data[0][0] - pos().data[0][0];
        auto OY = ray.origin.data[0][0] - pos().data[1][0];
        auto OZ = ray.origin.data[0][0] - pos().data[2][0];
        auto DX = ray.direction.data[0][0];
        auto DY = ray.direction.data[1][0];
        auto DZ = ray.direction.data[2][0];
        auto sum_d2 = DX * DX + DY * DY + DZ * DZ;
        auto sum_od = OX * DX + OY * DY + OZ * DZ;
        auto sum_o2 = OX * OX + OY * OY + OZ * OZ;
        auto base_k = sum_o2 - (_radius * _radius + _cylinderRadius * _cylinderRadius);

        auto a = sum_d2 * sum_d2;
        auto b = 4.0 * sum_d2 * sum_o2;
        auto c = 2.0 * sum_d2 * base_k + 4.0 * sum_od * sum_od + 4.0 * _radius * _radius * DZ * DZ;
        auto d = 4.0 * base_k * sum_od + 8.0 * _radius * _radius * OZ * DZ;
        auto e = base_k * base_k + 4.0 * _radius * _radius * OZ * OZ -
                 4.0 * _radius * _radius * _cylinderRadius * _cylinderRadius;

        // solveQuartic(a, b, c, d, e);
        return true;
    }

} // namespace Raytracer::plugin
