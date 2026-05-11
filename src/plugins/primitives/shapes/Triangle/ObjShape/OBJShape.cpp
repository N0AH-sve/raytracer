//
// Created by noah on 11/05/2026.
//

#include "OBJShape.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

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
                      matrix, math::makePoint<double, 3>({_Bpoint.at(0, 0), _Bpoint.at(1, 0), _Bpoint.at(1, 0)}))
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
                        rawIndex > 0 ? static_cast<std::size_t>(rawIndex - 1)
                                     : static_cast<std::size_t>(static_cast<int>(vertices.size()) + rawIndex);
                    indices.push_back(idx);
                }
                for (std::size_t i = 1; i + 1 < indices.size(); ++i) {
                    _triangles.emplace_back(vertices[indices[0]], vertices[indices[i]], vertices[indices[i + 1]]);
                }
            }
        }
    }

    bool OBJShape::hit(const math::Ray3d &ray, double tMin, double tMax, HitRecord &rec) const {
        HitRecord tmpRec;
        bool hitAnything = false;
        double closestSoFar = tMax;

        for (const auto &tri : _triangles) {
            if (tri.hit(ray, tMin, closestSoFar, tmpRec)) {
                hitAnything = true;
                closestSoFar = tmpRec.t;
                rec = tmpRec;
            }
        }
        return hitAnything;
    }

} // namespace Raytracer::plugin