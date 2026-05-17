/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#pragma once

#include "plugins/IPlugin.hpp"
#include "plugins/Plugins.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/transformations/ITransformation.hpp"
#include <memory>
#include <vector>

namespace Raytracer::plugin {
    class PrimitivesPlugin : public IPlugin {
    public:
        using TransformMatrix = math::Mat4d;

        PrimitivesPlugin() = default;
        ~PrimitivesPlugin() = default;
        std::vector<std::unique_ptr<Raytracer::IObject>> create(data::LibData &_libData) override;

    private:
        void createMaterialsFromLibData(data::LibData libData, std::unique_ptr<SceneObject> &sceneObject);
        void createTransformationsFromLibData(data::LibData libData,
                                              std::unique_ptr<SceneObject> &sceneObject,
                                              Models &models);
        Plugins _ShapePlugin{"./plugins/shapes"};
        Plugins _MaterialPlugin{"./plugins/materials"};
        Plugins _TransformationPlugin{"./plugins/transformations"};
    };
} // namespace Raytracer::plugin