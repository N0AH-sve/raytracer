#pragma once

#include "../ATriangle.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "utils/FuncObject.hpp"
#include "utils/RawValue.hpp"

#include <string>
#include <vector>

namespace Raytracer::plugin {

    class OBJTriangle : public ATriangle {
    public:
        OBJTriangle(const math::Matrix<double, 3, 1> &a,
                    const math::Matrix<double, 3, 1> &b,
                    const math::Matrix<double, 3, 1> &c) {
            _Apoint = a;
            _Bpoint = b;
            _Cpoint = c;
        }
        ~OBJTriangle() override = default;
        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        void bakeTransformation(const TransformMatrix &matrix) override;
    };

    class OBJShape : public AShape<OBJShape> {
    public:
        explicit OBJShape(data::LibData::Data<utils::RawValue> &data);
        OBJShape() = default;

        [[nodiscard]] bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        std::vector<OBJTriangle> _triangles{};

        void _loadOBJ(const std::string &path);

        std::map<std::string, utils::FuncObject> _setters = {
            {"file", [this](const data::LibData::Data<utils::RawValue> &data) {
                 _loadOBJ(std::get<std::string>(data.value));
             }}};
    };

} // namespace Raytracer::plugin