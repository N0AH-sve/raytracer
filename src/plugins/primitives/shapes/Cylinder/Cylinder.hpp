/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Cylinder
*/

#pragma once
#include "parsing/LibData.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include "utils/SpaceData.hpp"
#include <map>

namespace Raytracer::plugin {
    class Cylinder : public AShape<Cylinder> {
    public:
        void bakeTransformation(const TransformMatrix &matrix) override;

    public:
        Cylinder(data::LibData::Data<utils::RawValue> &data);
        Cylinder() = default;
        ~Cylinder() = default;

        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        std::optional<AABB> boundingBox() const override;
        double radius() const { return _radius; }
        double height() const { return _height; }

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"pos",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setPos(utils::SpaceData::getSpaceData(data));
             }},
            {"dir",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setDir(utils::SpaceData::getSpaceData(data));
             }},
            {"r", [this](const data::LibData::Data<utils::RawValue> &data) { _radius = std::get<double>(data.value); }},
            {"h",
             [this](const data::LibData::Data<utils::RawValue> &data) { _height = std::get<double>(data.value); }}};
        double _radius = 0.0;
        double _height = 0.0;
    };
} // namespace Raytracer::plugin