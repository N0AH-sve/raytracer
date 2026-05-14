#pragma once

#include "../ATriangle.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "raytrace/BVHNode.hpp"
#include "raytrace/IAccelerator.hpp"
#include "utils/FuncObject.hpp"
#include "utils/RawValue.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace Raytracer::plugin {
    class OBJTriangle : public ATriangle {
    public:
        using UV = std::array<double, 2>;

        OBJTriangle(const math::Matrix<double, 3, 1> &a,
                    const math::Matrix<double, 3, 1> &b,
                    const math::Matrix<double, 3, 1> &c,
                    UV uvA = {0.0, 0.0},
                    UV uvB = {0.0, 0.0},
                    UV uvC = {0.0, 0.0}) {
            _Apoint = a;
            _Bpoint = b;
            _Cpoint = c;
            _uvA = uvA;
            _uvB = uvB;
            _uvC = uvC;
        }
        ~OBJTriangle() override = default;
        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        UV _uvA{0.0, 0.0};
        UV _uvB{0.0, 0.0};
        UV _uvC{0.0, 0.0};
    };

    class OBJShape : public AShape<OBJShape> {
    public:
        explicit OBJShape(data::LibData::Data<utils::RawValue> &data);
        OBJShape() = default;

        [[nodiscard]] bool hit(const math::Ray3d &ray, double tMin, double tMax,
                               HitRecord &rec) const override;
        [[nodiscard]] std::optional<AABB> boundingBox() const override;
        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        class TriangleBVHLeaf : public IAccelerator {
        public:
            TriangleBVHLeaf(const OBJTriangle *tri, const AABB &box) : _tri(tri), _box(box) {}
            std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                         double tMax) const override;

        private:
            const OBJTriangle *_tri;
            AABB _box;
        };

        using BVHEntry = std::pair<const OBJTriangle *, AABB>;

        static std::unique_ptr<IAccelerator> _buildBVHTree(std::vector<BVHEntry> &entries,
                                                            std::size_t start, std::size_t end);

        std::vector<OBJTriangle> _triangles{};
        std::unique_ptr<IAccelerator> _innerBVH;
        AABB _overallAABB;

        void _loadOBJ(const std::string &path);
        void _buildBVH();

        std::map<std::string, utils::FuncObject> _setters = {
            {"file", [this](const data::LibData::Data<utils::RawValue> &data) {
                 _loadOBJ(std::get<std::string>(data.value));
             }}};
    };

} // namespace Raytracer::plugin
