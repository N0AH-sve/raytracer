//
// Created by noah on 11/05/2026.
//

#include "OBJShape.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace Raytracer::plugin {

    std::optional<HitRecord> OBJShape::TriangleBVHLeaf::hit(const math::Ray3d &ray, double tMin,
                                                              double tMax) const {
        if (!_box.hit(ray, tMin, tMax))
            return std::nullopt;
        HitRecord rec;
        if (!_tri->hit(ray, tMin, tMax, rec))
            return std::nullopt;
        return rec;
    }

    std::unique_ptr<IAccelerator> OBJShape::_buildBVHTree(std::vector<BVHEntry> &entries,
                                                           std::size_t start, std::size_t end) {
        std::size_t count = end - start;

        AABB box = entries[start].second;
        for (std::size_t i = start + 1; i < end; ++i)
            box = AABB::surrounding(box, entries[i].second);

        if (count == 1)
            return std::make_unique<TriangleBVHLeaf>(entries[start].first, entries[start].second);

        if (count == 2) {
            auto left = std::make_unique<TriangleBVHLeaf>(entries[start].first, entries[start].second);
            auto right =
                std::make_unique<TriangleBVHLeaf>(entries[start + 1].first, entries[start + 1].second);
            return std::make_unique<BVHNode>(std::move(left), std::move(right), box);
        }

        int axis = box.longestAxis();
        std::sort(entries.begin() + static_cast<long>(start), entries.begin() + static_cast<long>(end),
                  [axis](const BVHEntry &a, const BVHEntry &b) {
                      return a.second.centroid().data[axis][0] < b.second.centroid().data[axis][0];
                  });

        std::size_t mid = start + count / 2;
        auto left = _buildBVHTree(entries, start, mid);
        auto right = _buildBVHTree(entries, mid, end);
        return std::make_unique<BVHNode>(std::move(left), std::move(right), box);
    }

    bool OBJTriangle::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        if (!ATriangle::hit(ray, tMin, tMax, rec))
            return false;
        double bu = rec.u, bv = rec.v, bw = 1.0 - bu - bv;
        rec.u = bw * _uvA[0] + bu * _uvB[0] + bv * _uvC[0];
        rec.v = bw * _uvA[1] + bu * _uvB[1] + bv * _uvC[1];
        return true;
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

    void OBJShape::bakeTransformation(const TransformMatrix &matrix) {
        for (auto &tri : _triangles)
            tri.bakeTransformation(matrix);
        _buildBVH();
    }

    void OBJShape::_loadOBJ(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open())
            throw std::runtime_error("OBJShape: cannot open file: " + path);

        std::vector<math::Matrix<double, 3, 1>> vertices;
        std::vector<OBJTriangle::UV> texcoords;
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

            if (token == "vt") {
                double u = 0, v = 0;
                ss >> u >> v;
                texcoords.push_back({u, v});
                continue;
            }

            if (token == "f") {
                std::vector<std::size_t> vIdx;
                std::vector<int> vtIdx;
                std::string faceToken;

                while (ss >> faceToken) {
                    std::size_t s1 = faceToken.find('/');
                    int rawV = std::stoi(faceToken.substr(0, s1));
                    vIdx.push_back(rawV > 0
                        ? static_cast<std::size_t>(rawV - 1)
                        : static_cast<std::size_t>(static_cast<int>(vertices.size()) + rawV));

                    int vt = -1;
                    if (s1 != std::string::npos) {
                        std::size_t s2 = faceToken.find('/', s1 + 1);
                        std::string vtStr = faceToken.substr(s1 + 1,
                            s2 == std::string::npos ? std::string::npos : s2 - s1 - 1);
                        if (!vtStr.empty()) {
                            int rawVt = std::stoi(vtStr);
                            vt = rawVt > 0
                                ? rawVt - 1
                                : static_cast<int>(texcoords.size()) + rawVt;
                        }
                    }
                    vtIdx.push_back(vt);
                }

                auto getUV = [&](int idx) -> OBJTriangle::UV {
                    if (idx >= 0 && static_cast<std::size_t>(idx) < texcoords.size())
                        return texcoords[static_cast<std::size_t>(idx)];
                    return {0.0, 0.0};
                };

                for (std::size_t i = 1; i + 1 < vIdx.size(); ++i)
                    _triangles.emplace_back(
                        vertices[vIdx[0]], vertices[vIdx[i]], vertices[vIdx[i + 1]],
                        getUV(vtIdx[0]), getUV(vtIdx[i]), getUV(vtIdx[i + 1]));
            }
        }
        _buildBVH();
    }

    void OBJShape::_buildBVH() {
        if (_triangles.empty())
            return;

        std::vector<BVHEntry> entries;
        entries.reserve(_triangles.size());
        _overallAABB = AABB{};
        for (const auto &tri : _triangles) {
            if (auto bbox = tri.boundingBox()) {
                entries.emplace_back(&tri, *bbox);
                _overallAABB = AABB::surrounding(_overallAABB, *bbox);
            }
        }
        if (!entries.empty())
            _innerBVH = _buildBVHTree(entries, 0, entries.size());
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
