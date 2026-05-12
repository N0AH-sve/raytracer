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
#include "plugins/primitives/transformations/ITransformation.hpp"
#include <memory>

namespace Raytracer::plugin {
    class SceneObject : public IObject {
    public:
        SceneObject() = default;
        ~SceneObject() = default;

        void setMaterial(std::unique_ptr<IMaterial> material) { _material = std::move(material); }
        void setShape(std::unique_ptr<IObject> shape) {
            if (auto *s = dynamic_cast<IShape *>(shape.get())) {
                shape.release();
                _shape.reset(s);
            } else
                _shape.reset();
        }
        const IMaterial *material() const { return _material.get(); }
        IShape *shape() { return _shape.get(); }

        void setTransformation(std::unique_ptr<ITransformation> transformation) {
            _transformation = std::move(transformation);
        }
        const ITransformation *transformation() const { return _transformation.get(); }

    private:
        std::unique_ptr<IMaterial> _material;
        std::unique_ptr<IShape> _shape;
        std::unique_ptr<ITransformation> _transformation;
    };
} // namespace Raytracer::plugin