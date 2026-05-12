/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Matrix
*/

#pragma once

#include <array>
#include <cmath>
#include <compare>
#include <iostream>
#include <stdexcept>

namespace Raytracer::math {

    template <typename T, std::size_t Rows, std::size_t Cols>
    class Matrix {
    public:
        std::array<std::array<T, Cols>, Rows> data{};

        Matrix() = default;
        Matrix(const Matrix &) = default;
        Matrix &operator=(const Matrix &) = default;
        ~Matrix() = default;
        explicit Matrix(const std::array<std::array<T, Cols>, Rows> &arr) : data(arr) {}

        T &at(std::size_t r, std::size_t c) { return data[r][c]; }
        const T &at(std::size_t r, std::size_t c) const { return data[r][c]; }

        static Matrix identity() {
            static_assert(Rows == Cols, "identity() requires a square matrix");
            Matrix matrix;
            for (std::size_t i = 0; i < Rows; ++i)
                matrix.data[i][i] = T{1};
            return matrix;
        }

        Matrix operator*(T scalar) const {
            Matrix result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[r][c] = data[r][c] * scalar;
            return result;
        }

        Matrix &operator*=(T scalar) {
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    data[r][c] *= scalar;
            return *this;
        }

        Matrix operator/(T scalar) const {
            if (scalar == T{})
                throw std::runtime_error("Matrix: division by zero");
            Matrix result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[r][c] = data[r][c] / scalar;
            return result;
        }

        Matrix &operator/=(T scalar) {
            if (scalar == T{})
                throw std::runtime_error("Matrix: division by zero");
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    data[r][c] /= scalar;
            return *this;
        }

        Matrix operator+(const Matrix &other) const {
            Matrix result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[r][c] = data[r][c] + other.data[r][c];
            return result;
        }

        Matrix &operator+=(const Matrix &other) {
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    data[r][c] += other.data[r][c];
            return *this;
        }

        Matrix operator-(const Matrix &other) const {
            Matrix result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[r][c] = data[r][c] - other.data[r][c];
            return result;
        }

        Matrix &operator-=(const Matrix &other) {
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    data[r][c] -= other.data[r][c];
            return *this;
        }

        Matrix operator-() const {
            Matrix result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[r][c] = -data[r][c];
            return result;
        }

        template <std::size_t K>
        Matrix<T, Rows, K> operator*(const Matrix<T, Cols, K> &other) const {
            Matrix<T, Rows, K> result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t k = 0; k < K; ++k)
                    for (std::size_t c = 0; c < Cols; ++c)
                        result.data[r][k] += data[r][c] * other.data[c][k];
            return result;
        }

        Matrix<T, Cols, Rows> transpose() const {
            Matrix<T, Cols, Rows> result;
            for (std::size_t r = 0; r < Rows; ++r)
                for (std::size_t c = 0; c < Cols; ++c)
                    result.data[c][r] = data[r][c];
            return result;
        }

        T length() const {
            static_assert(Cols == 1, "length() is only valid on column vectors");
            T sum{};
            for (std::size_t r = 0; r < Rows; ++r)
                sum += data[r][0] * data[r][0];
            return std::sqrt(sum);
        }

        T lengthSquared() const {
            static_assert(Cols == 1, "lengthSquared() is only valid on column vectors");
            T sum{};
            for (std::size_t r = 0; r < Rows; ++r)
                sum += data[r][0] * data[r][0];
            return sum;
        }

        T dot(const Matrix &other) const {
            static_assert(Cols == 1, "dot() is only valid on column vectors");
            T sum{};
            for (std::size_t r = 0; r < Rows; ++r)
                sum += data[r][0] * other.data[r][0];
            return sum;
        }

        Matrix normalized() const {
            static_assert(Cols == 1, "normalized() is only valid on column vectors");
            T len = length();
            if (len == T{})
                throw std::runtime_error("Matrix: cannot normalize a zero vector");
            return *this / len;
        }

        Matrix cross(const Matrix &other) const {
            static_assert(Rows == 3 && Cols == 1, "cross() is only valid on 3-component column vectors");
            Matrix result;
            result.data[0][0] = data[1][0] * other.data[2][0] - data[2][0] * other.data[1][0];
            result.data[1][0] = data[2][0] * other.data[0][0] - data[0][0] * other.data[2][0];
            result.data[2][0] = data[0][0] * other.data[1][0] - data[1][0] * other.data[0][0];
            return result;
        }

        Matrix<T, 3, 1> toVec3() const {
            static_assert(Rows >= 3, "Matrix must have at least 3 rows to convert to Vec3");
            Matrix<T, 3, 1> out;
            for (std::size_t i = 0; i < 3; ++i)
                out.data[i] = data[i];
            return out;
        }

        Matrix inverse() const {
            static_assert(Rows == Cols, "Matrix must be square to be invertible.");

            Matrix aug = *this;
            Matrix inv = identity();

            for (std::size_t col = 0; col < Rows; ++col) {
                std::size_t pivot = col;

                for (std::size_t row = col + 1; row < Rows; ++row)
                    if (std::abs(aug.data[row][col]) > std::abs(aug.data[pivot][col]))
                        pivot = row;

                std::swap(aug.data[col], aug.data[pivot]);
                std::swap(inv.data[col], inv.data[pivot]);

                T div = aug.data[col][col];
                if (div == T{})
                    throw std::runtime_error("Matrix: not invertible");

                for (std::size_t c = 0; c < Cols; ++c) {
                    aug.data[col][c] /= div;
                    inv.data[col][c] /= div;
                }

                for (std::size_t row = 0; row < Rows; ++row) {
                    if (row == col)
                        continue;

                    T factor = aug.data[row][col];
                    for (std::size_t c = 0; c < Cols; ++c) {
                        aug.data[row][c] -= factor * aug.data[col][c];
                        inv.data[row][c] -= factor * inv.data[col][c];
                    }
                }
            }
            return inv;
        }

        std::strong_ordering operator<=>(const Matrix &) const = default;
        bool operator==(const Matrix &) const = default;
    };

    template <typename T, std::size_t Rows, std::size_t Cols>
    Matrix<T, Rows, Cols> operator*(T scalar, const Matrix<T, Rows, Cols> &m) {
        return m * scalar;
    }

    template <typename T, std::size_t D>
    Matrix<T, D + 1, 1> transformPoint(const Matrix<T, D + 1, D + 1> &mat, const Matrix<T, D + 1, 1> &point) {
        return mat * point;
    }

    template <typename T, std::size_t D>
    Matrix<T, D, 1> transformDir(const Matrix<T, D + 1, D + 1> &mat, const Matrix<T, D, 1> &vec) {
        Matrix<T, D + 1, 1> homo;
        for (std::size_t i = 0; i < D; ++i)
            homo.data[i][0] = vec.data[i][0];
        homo.data[D][0] = T{0};
        auto res = mat * homo;
        Matrix<T, D, 1> out;
        for (std::size_t i = 0; i < D; ++i)
            out.data[i][0] = res.data[i][0];
        return out;
    }

    template <typename T, std::size_t D>
    Matrix<T, D, 1> makeVec(const std::array<T, D> &coords) {
        Matrix<T, D, 1> v;
        for (std::size_t i = 0; i < D; ++i)
            v.data[i][0] = coords[i];
        return v;
    }

    template <typename T, std::size_t D>
    Matrix<T, D + 1, 1> makePoint(const std::array<T, D> &coords) {
        Matrix<T, D + 1, 1> p;
        for (std::size_t i = 0; i < D; ++i)
            p.data[i][0] = coords[i];
        p.data[D][0] = T{1};
        return p;
    }

    template <typename T>
    Matrix<T, 3, 3> makeRotation(T rx, T ry, T rz) {
        T cx = std::cos(rx), sx = std::sin(rx);
        T cy = std::cos(ry), sy = std::sin(ry);
        T cz = std::cos(rz), sz = std::sin(rz);
        Matrix<T, 3, 3> Rx{{{{{1, 0, 0}}, {{0, cx, -sx}}, {{0, sx, cx}}}}};
        Matrix<T, 3, 3> Ry{{{{{cy, 0, sy}}, {{0, 1, 0}}, {{-sy, 0, cy}}}}};
        Matrix<T, 3, 3> Rz{{{{{cz, -sz, 0}}, {{sz, cz, 0}}, {{0, 0, 1}}}}};
        return Rz * Ry * Rx;
    }

    template <typename T, std::size_t Rows, std::size_t Cols>
    std::ostream &operator<<(std::ostream &os, const Matrix<T, Rows, Cols> &mat) {
        for (std::size_t r = 0; r < Rows; ++r) {
            os << "[ ";
            for (std::size_t c = 0; c < Cols; ++c) {
                os << mat.data[r][c];
                if (c + 1 < Cols)
                    os << ", ";
            }
            os << " ]";
            if (r + 1 < Rows)
                os << "\n";
        }
        return os;
    }

    using Vec3f = Matrix<float, 3, 1>;
    using Vec3d = Matrix<double, 3, 1>;
    using Vec4f = Matrix<float, 4, 1>;
    using Vec4d = Matrix<double, 4, 1>;
    using Mat3f = Matrix<float, 3, 3>;
    using Mat3d = Matrix<double, 3, 3>;
    using Mat4f = Matrix<float, 4, 4>;
    using Mat4d = Matrix<double, 4, 4>;

} // namespace Raytracer::math
