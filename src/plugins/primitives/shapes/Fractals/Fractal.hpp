/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Fractal
*/

#pragma once
#include "parsing/LibData.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include "utils/SpaceData.hpp"
#include <cstddef>
#include <map>

namespace Raytracer::plugin {
    class Fractal : public Raytracer::plugin::AShape<Fractal> {
    public:
        Fractal(data::LibData::Data<utils::RawValue> &data);
        Fractal() = default;
        ~Fractal() = default;

        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        std::optional<AABB> boundingBox() const override;
        void bakeTransformation(const TransformMatrix &matrix) override;

    protected:
    private:
        double mandelbulb(const math::Vec3d &point) const;
        double sierpinski(const math::Vec3d &point) const;
        double sierpinskiRecursive(const math::Vec3d &point, std::size_t depth) const;
        static double tetrahedron(const math::Vec3d &point);
        double distanceEstimator(const math::Vec3d &point) const;
        bool intersectBounds(const math::Ray3d &ray, double tMin, double tMax,
                             double &entry, double &exit) const;
        math::Vec3d estimateNormal(const math::Vec3d &point) const;
        std::map<std::string, utils::FuncObject> _setters = {
            {"pos", [this](const data::LibData::Data<utils::RawValue> &data) {
                    setPos(utils::SpaceData::getSpaceData(data));
                }},
            {"dir", [this](const data::LibData::Data<utils::RawValue> &data) {
                    setDir(utils::SpaceData::getSpaceData(data));
                }},
            {"radius", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _radius = std::get<double>(data.value);
                    if (_radius <= 0.0)
                        _radius = 1.0;
                }},
            {"bailout", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _bailout = std::get<double>(data.value);
                }},
            {"iterations", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _maxIter = static_cast<std::size_t>(std::get<int>(data.value));
                }},
            {"max_distance", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _maxDistance = std::get<double>(data.value);
                }},
            {"max_steps", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _maxSteps = static_cast<std::size_t>(std::get<int>(data.value));
                }},
            {"epsilon", [this](const data::LibData::Data<utils::RawValue> &data) {
                    _epsilon = std::get<double>(data.value);
                }},
            {"type", [this](const data::LibData::Data<utils::RawValue> &data) {
                _fractalType = std::get<std::string>(data.value);
            }},
            {"power", [this](const data::LibData::Data<utils::RawValue> &data) {
                _power = std::get<double>(data.value);
            }},
            {"scale", [this](const data::LibData::Data<utils::RawValue> &data) {
                _scale = std::get<double>(data.value);
            }},
        };
        std::string _fractalType = "mandelbulb";
        double _radius = 1.0;
        double _bailout = 1.0;
        std::size_t _maxIter = 50;
        double _maxDistance = 100.0;
        std::size_t _maxSteps = 100;
        double _epsilon = 1e-8;
        double _power = 8.0;
        double _scale = 2.0;
    };
}
