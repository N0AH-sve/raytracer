/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Plane
*/

#pragma once
#include "parsing/LibData.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include <map>

namespace Raytracer::plugin {
    enum class Axis { X = 0, Y = 1, Z = 2 };

    class Plane : public AShape<Plane> {
    public:
        void bakeTransformation(const TransformMatrix &matrix) override;

    public:
        Plane(data::LibData::Data<utils::RawValue> &data);
        Plane() = default;
        ~Plane() = default;

        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"axis",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 const auto &s = std::get<std::string>(data.value);
                 switch (s.front()) {
                 case 'x':
                 case 'X':
                     _axis = Axis::X;
                     break;
                 case 'y':
                 case 'Y':
                     _axis = Axis::Y;
                     break;
                 case 'z':
                 case 'Z':
                     _axis = Axis::Z;
                     break;
                 default:
                     break;
                 }
             }},
            {"position",
             [this](const data::LibData::Data<utils::RawValue> &data) { _position = std::get<double>(data.value); }},
        };
        Axis _axis = Axis::Z;
        double _position = 0.0;
    };
} // namespace Raytracer::plugin
