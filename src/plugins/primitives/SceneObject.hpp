/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** SceneObject
*/

#pragma once
#include "IObject.hpp"
#include "plugins/primitives/materials/IMaterial.hpp"
#include "plugins/primitives/shapes/IShape.hpp"
#include <memory>
#include <vector>

namespace Raytracer::plugin {
    class SceneObject : public IObject {
    public:
        SceneObject(std::vector<std::unique_ptr<IObject>> materials, std::unique_ptr<IObject> shape) {
            for (auto &material : materials) {
                _materials.push_back(std::unique_ptr<IMaterial>(dynamic_cast<IMaterial *>(material.release())));
            }
            _shape = std::unique_ptr<IShape>(dynamic_cast<IShape *>(shape.release()));
        }
        SceneObject() = default;
        ~SceneObject() = default;

        void addMaterial(std::unique_ptr<IObject> material) {
            _materials.push_back(std::unique_ptr<IMaterial>(dynamic_cast<IMaterial *>(material.release())));
        }
        void setShape(std::unique_ptr<IObject> shape) {
            _shape = std::unique_ptr<IShape>(dynamic_cast<IShape *>(shape.release()));
        }
        std::vector<std::unique_ptr<IMaterial>> &materials() { return _materials; }
        IShape *shape() { return _shape.get(); }

    protected:
    private:
        std::vector<std::unique_ptr<IMaterial>> _materials;
        std::unique_ptr<IShape> _shape;
    };
} // namespace Raytracer::plugin