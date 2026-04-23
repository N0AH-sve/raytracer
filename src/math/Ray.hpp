/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Ray
*/

#pragma once
#include "Matrix.hpp"
#include <array>

namespace RayTracer {

    template <typename T, std::size_t D = 3>
    class Ray {
    public:
        using Point = math::Matrix<T, D + 1, 1>;
        using Dir = math::Matrix<T, D, 1>;

        Point origin;
        Dir direction;

        Ray() {
            origin.data[D][0] = T{1};
            direction.data[0][0] = T{1};
        }

        Ray(const Point &o, const Dir &d) : origin(o), direction(d) {}
        Ray(const Ray &) = default;
        Ray &operator=(const Ray &) = default;
        ~Ray() = default;

        Point at(T t) const {
            Point result = origin;
            for (std::size_t i = 0; i < D; ++i)
                result.data[i][0] += direction.data[i][0] * t;
            return result;
        }
        Ray normalized() const { return Ray(origin, direction.normalized()); }
        Ray transformed(const math::Matrix<T, D + 1, D + 1> &mat) const {
            return Ray(math::transformPoint<T, D>(mat, origin), math::transformDir<T, D>(mat, direction));
        }
    };

    using Ray3f = Ray<float, 3>;
    using Ray3d = Ray<double, 3>;

} // namespace RayTracer
