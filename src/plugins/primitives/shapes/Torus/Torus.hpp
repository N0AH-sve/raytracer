#pragma once
#include "math/Ray.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include "utils/SpaceData.hpp"
namespace Raytracer::plugin {

    class Torus : public AShape<Torus> {
    public:
        Torus(data::LibData::Data<utils::RawValue> &data);
        Torus() = default;
        ~Torus() override = default;

        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        std::optional<AABB> boundingBox() const override;
        [[nodiscard]] double radius() const { return _radius; }
        [[nodiscard]] double cylinderRadius() const { return _cylinderRadius; }

        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        [[nodiscard]] std::vector<double> solveQuadratic(double a, double b, double c) const;
        [[nodiscard]] std::vector<double> solveCubic(double a, double b, double c, double d) const;
        [[nodiscard]] std::vector<double> solveQuartic(double a, double b, double c, double d, double e) const;

        double _radius{0.0};
        double _cylinderRadius{0.0};
        std::map<std::string, utils::FuncObject> _setters = {
            {"pos",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setPos(utils::SpaceData::getSpaceData(data));
             }},
            {"dir",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setDir(utils::SpaceData::getSpaceData(data));
             }},
            {"r",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 _cylinderRadius = std::get<double>(data.value);
             }},
            {"R",
             [this](const data::LibData::Data<utils::RawValue> &data) { _radius = std::get<double>(data.value); }}};
    };

} // namespace Raytracer::plugin