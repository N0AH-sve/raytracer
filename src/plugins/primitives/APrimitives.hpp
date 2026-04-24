/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** APrimitives
*/

#pragma once
#include "IPrimitives.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"
#include <array>
#include "LibData.hpp"

namespace Raytracer::plugin {
    class APrimitives : public IPrimitives {
    public:
        APrimitives(math::Matrix<double, 3, 1> pos, Color color) : _pos(pos), _color(color) {};
        APrimitives() = default;
        virtual ~APrimitives() = default;

        [[nodiscard]] Color color() const { return _color; }
        void setColor(const Color &color) { _color = color; }

        [[nodiscard]] math::Matrix<double, 3, 1> pos() const { return _pos; }
        [[nodiscard]] double x() const { return _pos.data[0][0]; }
        [[nodiscard]] double y() const { return _pos.data[1][0]; }
        [[nodiscard]] double z() const { return _pos.data[2][0]; }
        void setX(double x) { _pos.data[0][0] = x; }
        void setY(double y) { _pos.data[1][0] = y;}
        void setZ(double z) { _pos.data[2][0] = z; }
        virtual double hit(const math::Ray3d &ray) const = 0;

        void setPos(const data::LibData::Data<utils::RawValue> &data);
        void setColor(const data::LibData::Data<utils::RawValue> &data);
    protected:
    private:
        Color _color = {0, 0, 0};
        math::Matrix<double, 3, 1> _pos{{{{0.0}, {0.0}, {0.0}}}};};
}