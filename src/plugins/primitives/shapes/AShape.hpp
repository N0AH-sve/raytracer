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
    class AShape : public IPlugin, public IShape {
    public:
        AShape() = default;
        ~AShape() = default;

        std::vector<std::unique_ptr<IObject>> createClass(data::LibData &libData) {
            std::vector<std::unique_ptr<IObject>> objects;

            objects.push_back(std::make_unique<T>(libData.data()));
            return objects;
        }
        std::vector<std::unique_ptr<IObject>> create(data::LibData &libData) override { return createClass(libData); }

        void setPos(const math::Matrix<double, 3, 1> &pos) { _pos = pos; }
        void setDir(const math::Matrix<double, 3, 1> &dir) { _dir = dir; }
        math::Matrix<double, 3, 1> pos() const { return _pos; }
        math::Matrix<double, 3, 1> dir() const { return _dir; }

    private:
        math::Matrix<double, 3, 1> _pos{{{{0.0}, {0.0}, {0.0}}}};
        math::Matrix<double, 3, 1> _dir{{{{0}, {1.0}, {0}}}};
    };
} // namespace Raytracer::plugin