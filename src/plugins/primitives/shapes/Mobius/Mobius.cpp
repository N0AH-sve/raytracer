/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Mobius
*/

#include "Mobius.hpp"
#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace Raytracer::plugin {

    Mobius::Vtx Mobius::_vtx(double u, double v) const {
        double cu2 = std::cos(u * 0.5), su2 = std::sin(u * 0.5);
        double cu = std::cos(u), su = std::sin(u);
        double r = _radius + v * cu2;
        auto c = pos();

        Vtx vtx;
        vtx.pos.data[0][0] = c.data[0][0] + r * cu;
        vtx.pos.data[1][0] = c.data[1][0] + r * su;
        vtx.pos.data[2][0] = c.data[2][0] + v * su2;

        math::Vec3d dpdu, dpdv;
        dpdu.data[0][0] = -r * su - v * su2 * cu * 0.5;
        dpdu.data[1][0] = r * cu - v * su2 * su * 0.5;
        dpdu.data[2][0] = v * cu2 * 0.5;
        dpdv.data[0][0] = cu2 * cu;
        dpdv.data[1][0] = cu2 * su;
        dpdv.data[2][0] = su2;

        auto nrm = dpdu.cross(dpdv);
        double len = nrm.length();
        vtx.nrm = (len > 1e-10) ? nrm / len : math::makeVec<double, 3>({0.0, 0.0, 1.0});

        vtx.u = u / (2.0 * std::numbers::pi);
        vtx.v = (v + _width) / (2.0 * _width);
        return vtx;
    }

    bool Mobius::Tri::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        math::Vec3d edge1 = b.pos - a.pos;
        math::Vec3d edge2 = c.pos - a.pos;
        math::Vec3d pvec  = ray.direction.cross(edge2);
        double det = edge1.dot(pvec);
        if (std::abs(det) < 1e-8)
            return false;
        double inv = 1.0 / det;
        math::Vec3d tvec = ray.origin.toVec3() - a.pos;
        double bu = tvec.dot(pvec) * inv;
        if (bu < 0.0 || bu > 1.0)
            return false;
        math::Vec3d qvec = tvec.cross(edge1);
        double bv = ray.direction.dot(qvec) * inv;
        if (bv < 0.0 || bu + bv > 1.0)
            return false;
        double t = edge2.dot(qvec) * inv;
        if (t <= tMin || t >= tMax)
            return false;

        double bw = 1.0 - bu - bv;
        rec.t = t;
        rec.point = ray.at(t).toVec3();

        math::Vec3d nrm;
        nrm.data[0][0] = bw * a.nrm.data[0][0] + bu * b.nrm.data[0][0] + bv * c.nrm.data[0][0];
        nrm.data[1][0] = bw * a.nrm.data[1][0] + bu * b.nrm.data[1][0] + bv * c.nrm.data[1][0];
        nrm.data[2][0] = bw * a.nrm.data[2][0] + bu * b.nrm.data[2][0] + bv * c.nrm.data[2][0];
        double nlen = nrm.length();
        if (nlen > 1e-10)
            nrm = nrm / nlen;
        else
            nrm = edge1.cross(edge2).normalized();

        rec.frontFace = ray.direction.dot(nrm) < 0.0;
        rec.normal    = rec.frontFace ? nrm : -nrm;
        rec.u = bw * a.u + bu * b.u + bv * c.u;
        rec.v = bw * a.v + bu * b.v + bv * c.v;
        return true;
    }

    std::optional<HitRecord> Mobius::TriLeaf::hit(const math::Ray3d &ray, double tMin,
                                                    double tMax) const {
        if (!_box.hit(ray, tMin, tMax))
            return std::nullopt;
        HitRecord rec;
        if (!_tri->hit(ray, tMin, tMax, rec))
            return std::nullopt;
        return rec;
    }

    std::unique_ptr<IAccelerator> Mobius::_buildTree(std::vector<Entry> &entries,
                                                      std::size_t start, std::size_t end) {
        std::size_t count = end - start;
        AABB box = entries[start].second;
        for (std::size_t i = start + 1; i < end; ++i)
            box = AABB::surrounding(box, entries[i].second);

        if (count == 1)
            return std::make_unique<TriLeaf>(entries[start].first, entries[start].second);
        if (count == 2)
            return std::make_unique<BVHNode>(
                std::make_unique<TriLeaf>(entries[start].first, entries[start].second),
                std::make_unique<TriLeaf>(entries[start + 1].first, entries[start + 1].second),
                box);

        int axis = box.longestAxis();
        std::sort(entries.begin() + static_cast<long>(start),
                  entries.begin() + static_cast<long>(end),
                  [axis](const Entry &a, const Entry &b) {
                      return a.second.centroid().data[axis][0] < b.second.centroid().data[axis][0];
                  });
        std::size_t mid = start + count / 2;
        return std::make_unique<BVHNode>(_buildTree(entries, start, mid),
                                          _buildTree(entries, mid, end), box);
    }

    void Mobius::_buildMesh() {
        _triangles.clear();
        const double twoPi = 2.0 * std::numbers::pi;

        auto getVtx = [&](int col, int row) -> Vtx {
            double u, v;
            if (col < N_U) {
                u = static_cast<double>(col) / N_U * twoPi;
                v = -_width + static_cast<double>(row) / N_V * 2.0 * _width;
            } else {
                u = 0.0;
                v = -_width + static_cast<double>(N_V - row) / N_V * 2.0 * _width;
            }
            auto vtx = _vtx(u, v);
            if (col == N_U)
                vtx.u = 1.0;
            return vtx;
        };

        _triangles.reserve(N_U * N_V * 2);
        for (int i = 0; i < N_U; ++i) {
            for (int j = 0; j < N_V; ++j) {
                Vtx p00 = getVtx(i, j);
                Vtx p10 = getVtx(i + 1, j);
                Vtx p01 = getVtx(i, j + 1);
                Vtx p11 = getVtx(i + 1, j + 1);
                _triangles.push_back({p00, p10, p11});
                _triangles.push_back({p00, p11, p01});
            }
        }
        _buildBVH();
    }

    void Mobius::_buildBVH() {
        if (_triangles.empty())
            return;
        _aabb = AABB{};
        std::vector<Entry> entries;
        entries.reserve(_triangles.size());
        for (const auto &tri : _triangles) {
            constexpr double eps = 1e-4;
            math::Vec3d mn, mx;
            for (int i = 0; i < 3; ++i) {
                mn.data[i][0] = std::min({tri.a.pos.data[i][0], tri.b.pos.data[i][0], tri.c.pos.data[i][0]}) - eps;
                mx.data[i][0] = std::max({tri.a.pos.data[i][0], tri.b.pos.data[i][0], tri.c.pos.data[i][0]}) + eps;
            }
            AABB box{mn, mx};
            entries.emplace_back(&tri, box);
            _aabb = AABB::surrounding(_aabb, box);
        }
        _bvh = _buildTree(entries, 0, entries.size());
    }

    Mobius::Mobius(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
        _buildMesh();
    }

    bool Mobius::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        if (!_bvh)
            return false;
        auto result = _bvh->hit(ray, tMin, tMax);
        if (!result)
            return false;
        rec = *result;
        return true;
    }

    std::optional<AABB> Mobius::boundingBox() const {
        if (_triangles.empty())
            return std::nullopt;
        return _aabb;
    }

    void Mobius::bakeTransformation(const TransformMatrix &matrix) {
        AShape<Mobius>::bakeTransformation(matrix);
        double scale = std::sqrt(matrix.at(0, 0) * matrix.at(0, 0) +
                                  matrix.at(1, 0) * matrix.at(1, 0) +
                                  matrix.at(2, 0) * matrix.at(2, 0));
        _radius *= scale;
        _width  *= scale;
        _buildMesh();
    }

} // namespace Raytracer::plugin
