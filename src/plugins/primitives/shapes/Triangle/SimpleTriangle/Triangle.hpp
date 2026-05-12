#pragma once
#include "../ATriangle.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include "utils/SpaceData.hpp"

namespace Raytracer::plugin {
    class Triangle : public ATriangle, public AShape<Triangle> {

    public:
        explicit Triangle(data::LibData::Data<utils::RawValue> &data);
        Triangle() = default;
        ~Triangle() = default;

        [[nodiscard]] bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        [[nodiscard]] std::optional<AABB> boundingBox() const override { return ATriangle::boundingBox(); }
        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"X",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 _Apoint = utils::SpaceData::getSpaceData(data);
             }},
            {"Y",
            [this](const data::LibData::Data<utils::RawValue> &data) {
                _Bpoint = utils::SpaceData::getSpaceData(data);
            }},
            {"Z", [this](const data::LibData::Data<utils::RawValue> &data) {
                 _Cpoint = utils::SpaceData::getSpaceData(data);
             }}};
    };
} // namespace Raytracer::plugin