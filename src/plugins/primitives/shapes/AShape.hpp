/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AShapePlugin
*/

#pragma once
#include "IShape.hpp"
#include "math/Matrix.hpp"
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {
    template <typename T>
    class AShape : public IPlugin, virtual public IShape {
    public:
        AShape() = default;
        ~AShape() = default;

        std::vector<std::unique_ptr<IObject>> create(data::LibData &libData) override {
            std::vector<std::unique_ptr<IObject>> objects;
            objects.push_back(std::make_unique<T>(libData.data()));
            return objects;
        }

        void setPos(const math::Matrix<double, 3, 1> &pos) { _pos = pos; }
        void setDir(const math::Matrix<double, 3, 1> &dir) { _dir = dir; }
        math::Matrix<double, 3, 1> pos() const { return _pos; }
        math::Matrix<double, 3, 1> dir() const { return _dir; }
        void bakeBaseCoords(const TransformMatrix &matrix) {
            bakePosition(matrix);
            bakeDirection(matrix);
        }
        void bakeTransformation(const TransformMatrix &matrix) override { bakeBaseCoords(matrix); }

    private:
        void bakePosition(const TransformMatrix &matrix) {
            std::array<double, 3> coords = {_pos.at(0, 0), _pos.at(1, 0), _pos.at(2, 0)};
            auto p4 = math::makePoint<double, 3>(coords);
            _pos = math::transformPoint<double, 3>(matrix, p4).toVec3();
        }

        void bakeDirection(const TransformMatrix &matrix) {
            _dir = math::transformDir<double, 3>(matrix, _dir).normalized();
        }

        math::Matrix<double, 3, 1> _pos{{{{0.0}, {0.0}, {0.0}}}};
        math::Matrix<double, 3, 1> _dir{{{{0}, {1.0}, {0}}}};
    };
} // namespace Raytracer::plugin