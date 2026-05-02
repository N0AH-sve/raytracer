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

namespace Raytracer::plugin {
    class SceneObject : public IObject {
    public:
        SceneObject() = default;
        ~SceneObject() = default;

        void setMaterial(std::unique_ptr<IMaterial> material) { _material = std::move(material); }
        void setShape(std::unique_ptr<IObject> shape) {
            _shape = std::unique_ptr<IShape>(dynamic_cast<IShape *>(shape.release()));
        }
        const IMaterial *material() const { return _material.get(); }
        IShape *shape() { return _shape.get(); }

    private:
        std::unique_ptr<IMaterial> _material;
        std::unique_ptr<IShape> _shape;
    };
} // namespace Raytracer::plugin