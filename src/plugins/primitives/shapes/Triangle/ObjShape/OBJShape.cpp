//
// Created by noah on 11/05/2026.
//

#include "OBJShape.hpp"
#include "raytrace/BVHNode.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

    class TriangleBVHLeaf : public Raytracer::IAccelerator {
    public:
        TriangleBVHLeaf(const Raytracer::plugin::OBJTriangle *tri, const Raytracer::AABB &box)
            : _tri(tri), _box(box) {}

        std::optional<Raytracer::HitRecord> hit(const Raytracer::math::Ray3d &ray, double tMin,
                                                 double tMax) const override {
            if (!_box.hit(ray, tMin, tMax))
                return std::nullopt;
            Raytracer::HitRecord rec;
            if (!_tri->hit(ray, tMin, tMax, rec))
                return std::nullopt;
            return rec;
        }

    private:
        const Raytracer::plugin::OBJTriangle *_tri;
        Raytracer::AABB _box;
    };

    using Entry = std::pair<const Raytracer::plugin::OBJTriangle *, Raytracer::AABB>;

    std::unique_ptr<Raytracer::IAccelerator> buildBVH(std::vector<Entry> &entries, std::size_t start,
                                                       std::size_t end) {
        std::size_t count = end - start;

        Raytracer::AABB box = entries[start].second;
        for (std::size_t i = start + 1; i < end; ++i)
            box = Raytracer::AABB::surrounding(box, entries[i].second);

        if (count == 1)
            return std::make_unique<TriangleBVHLeaf>(entries[start].first, entries[start].second);

        if (count == 2) {
            auto left = std::make_unique<TriangleBVHLeaf>(entries[start].first, entries[start].second);
            auto right = std::make_unique<TriangleBVHLeaf>(entries[start + 1].first, entries[start + 1].second);
            return std::make_unique<Raytracer::BVHNode>(std::move(left), std::move(right), box);
        }

        int axis = box.longestAxis();
        std::sort(entries.begin() + static_cast<long>(start),
                  entries.begin() + static_cast<long>(end),
                  [axis](const Entry &a, const Entry &b) {
                      return a.second.centroid().data[axis][0] < b.second.centroid().data[axis][0];
                  });

        std::size_t mid = start + count / 2;
        auto left = buildBVH(entries, start, mid);
        auto right = buildBVH(entries, mid, end);
        return std::make_unique<Raytracer::BVHNode>(std::move(left), std::move(right), box);
    }

} // namespace

namespace Raytracer::plugin {

    bool OBJTriangle::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        // If ATriangle has a hit implementation, delegate to it. Otherwise, implement intersection here.
        // return ATriangle::hit(ray, tMin, tMax, rec);
        return false; // Placeholder
    }

    void OBJShape::bakeTransformation(const TransformMatrix &matrix) {
        for (auto &tri : _triangles) {
            tri.bakeTransformation(matrix);
        }
    }

    void OBJTriangle::bakeTransformation(const TransformMatrix &matrix) {
        _Apoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Apoint.at(0, 0), _Apoint.at(1, 0), _Apoint.at(2, 0)}))
                      .toVec3();
        _Bpoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Bpoint.at(0, 0), _Bpoint.at(1, 0), _Bpoint.at(2, 0)}))
                      .toVec3();
        _Cpoint = math::transformPoint<double, 3>(
                      matrix, math::makePoint<double, 3>({_Cpoint.at(0, 0), _Cpoint.at(1, 0), _Cpoint.at(2, 0)}))
                      .toVec3();
    }

    OBJShape::OBJShape(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    void OBJShape::_loadOBJ(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open())
            throw std::runtime_error("OBJShape: cannot open file: " + path);
        std::vector<math::Matrix<double, 3, 1>> vertices;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#')
                continue;
            std::istringstream ss(line);
            std::string token;
            ss >> token;
            if (token == "v") {
                double x = 0, y = 0, z = 0;
                ss >> x >> y >> z;
                math::Matrix<double, 3, 1> v{};
                v.data[0][0] = x;
                v.data[1][0] = y;
                v.data[2][0] = z;
                vertices.push_back(v);
                continue;
            }
            if (token == "f") {
                std::vector<std::size_t> indices;
                std::string faceToken;
                while (ss >> faceToken) {
                    const std::string indexStr = faceToken.substr(0, faceToken.find('/'));
                    const int rawIndex = std::stoi(indexStr);
                    const std::size_t idx =
                        rawIndex > 0
                            ? static_cast<std::size_t>(rawIndex - 1)
                            : static_cast<std::size_t>(static_cast<int>(vertices.size()) + rawIndex);
                    indices.push_back(idx);
                }
                for (std::size_t i = 1; i + 1 < indices.size(); ++i)
                    _triangles.emplace_back(vertices[indices[0]], vertices[indices[i]], vertices[indices[i + 1]]);
            }
        }
        _buildBVH();
    }

    void OBJShape::_buildBVH() {
        if (_triangles.empty())
            return;

        std::vector<Entry> entries;
        entries.reserve(_triangles.size());
        _overallAABB = AABB{};
        for (const auto &tri : _triangles) {
            if (auto bbox = tri.boundingBox()) {
                entries.emplace_back(&tri, *bbox);
                _overallAABB = AABB::surrounding(_overallAABB, *bbox);
            }
        }
        if (!entries.empty())
            _innerBVH = buildBVH(entries, 0, entries.size());
    }

    bool OBJShape::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        if (!_innerBVH)
            return false;
        auto result = _innerBVH->hit(ray, tMin, tMax);
        if (!result)
            return false;
        rec = *result;
        return true;
    }

    std::optional<AABB> OBJShape::boundingBox() const {
        if (_triangles.empty())
            return std::nullopt;
        return _overallAABB;
    }

} // namespace Raytracer::plugin
