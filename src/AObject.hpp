/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AObject
*/

#pragma once
#include "IObject.hpp"
#include "math/Matrix.hpp"
#include "parsing/LibData.hpp"
#include "utils/Color.hpp"
#include <array>

namespace Raytracer {
    class AObject : public IObject {
    public:
        AObject() = default;
        virtual ~AObject() = default;
        [[nodiscard]] Color color() const { return _color; }
        void setColor(const Color &color) { _color = color; }
        [[nodiscard]] math::Matrix<double, 3, 1> pos() const { return _pos; }
        [[nodiscard]] math::Matrix<double, 3, 1> dir() const { return _dir; }
        [[nodiscard]] TransformMatrix getTransformation() const { return _trans; }
        void setPos_x(double x) { _pos.data[0][0] = x; }
        void setPos_y(double y) { _pos.data[1][0] = y; }
        void setPos_z(double z) { _pos.data[2][0] = z; }
        void setDir_x(double x) { _dir.data[0][0] = x; }
        void setDir_y(double y) { _dir.data[1][0] = y; }
        void setDir_z(double z) { _dir.data[2][0] = z; }

        void setPos(const data::LibData::Data<utils::RawValue> &data);
        void setColor(const data::LibData::Data<utils::RawValue> &data);
        void setDir(const data::LibData::Data<utils::RawValue> &data);

    protected:
    private:
        Color _color = {255, 255, 255, 255};
        math::Matrix<double, 3, 1> _pos{{{{0.0}, {0.0}, {0.0}}}};
        math::Matrix<double, 3, 1> _dir{{{{0}, {1.0}, {0}}}};
        TransformMatrix _trans{TransformMatrix::identity()};
    };
} // namespace Raytracer