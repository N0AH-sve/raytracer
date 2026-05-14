/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Mobius
*/

#pragma once
#include "parsing/LibData.hpp"
#include "plugins/primitives/shapes/AShape.hpp"
#include "raytrace/BVHNode.hpp"
#include "raytrace/IAccelerator.hpp"
#include "utils/FuncObject.hpp"
#include "utils/SpaceData.hpp"
#include <map>
#include <memory>
#include <vector>

namespace Raytracer::plugin {
    class Mobius : public AShape<Mobius> {
    public:
        explicit Mobius(data::LibData::Data<utils::RawValue> &data);
        Mobius() = default;

        bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const override;
        std::optional<AABB> boundingBox() const override;
        void bakeTransformation(const TransformMatrix &matrix) override;

    private:
        static constexpr int N_U = 256;
        static constexpr int N_V = 16;

        double _radius{1.0};
        double _width{0.3};

        struct Vtx {
            math::Vec3d pos;
            math::Vec3d nrm;
            double u{0.0}, v{0.0};
        };

        struct Tri {
            Vtx a, b, c;
            bool hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const;
        };

        class TriLeaf : public IAccelerator {
        public:
            TriLeaf(const Tri *tri, const AABB &box) : _tri(tri), _box(box) {}
            std::optional<HitRecord> hit(const math::Ray3d &ray, double tMin,
                                         double tMax) const override;
        private:
            const Tri *_tri;
            AABB _box;
        };

        using Entry = std::pair<const Tri *, AABB>;
        static std::unique_ptr<IAccelerator> _buildTree(std::vector<Entry> &, std::size_t, std::size_t);

        std::vector<Tri> _triangles;
        std::unique_ptr<IAccelerator> _bvh;
        AABB _aabb;

        Vtx _vtx(double u, double v) const;
        void _buildMesh();
        void _buildBVH();

        std::map<std::string, utils::FuncObject> _setters = {
            {"pos",   [this](const data::LibData::Data<utils::RawValue> &d) { setPos(utils::SpaceData::getSpaceData(d)); }},
            {"r",     [this](const data::LibData::Data<utils::RawValue> &d) { _radius = std::get<double>(d.value); }},
            {"width", [this](const data::LibData::Data<utils::RawValue> &d) { _width  = std::get<double>(d.value); }}
        };
    };
} // namespace Raytracer::plugin
