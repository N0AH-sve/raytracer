/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"
#include "IObject.hpp"
#include "LibData.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include <memory>
#include <utility>

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<IObject>> PrimitivesPlugin::create(data::LibData &_libData) {
        std::vector<std::unique_ptr<IObject>> objects;
        for (auto &param : _libData.data().parameters) {
            for (auto &object : param.parameters) {
                std::unique_ptr<SceneObject> sceneObject = std::make_unique<SceneObject>();
                if (_ShapePlugin.pluginInfos().find(param.name) == _ShapePlugin.pluginInfos().end())
                    continue;
                _ShapePlugin.createObjectsFromLibDataAs(param.name, object);
                sceneObject->setShape(std::move(_ShapePlugin.pluginInfos().at(param.name).objects.back()));
                createMaterialsFromLibData(object, sceneObject);
                objects.push_back(std::move(sceneObject));
            }
        }

        return objects;
    }

    void PrimitivesPlugin::createMaterialsFromLibData(data::LibData libData,
                                                      std::unique_ptr<SceneObject> &sceneObject) {
        for (auto &param : libData.data().parameters) {
            if (param.name != "material")
                continue;
            for (auto &matParam : param.parameters) {
                if (_MaterialPlugin.pluginInfos().find(matParam.name) == _MaterialPlugin.pluginInfos().end())
                    continue;
                _MaterialPlugin.createObjectsFromLibData(matParam);
                sceneObject->addMaterial(std::move(_MaterialPlugin.pluginInfos().at(matParam.name).objects.back()));
            }
        }
    }
} // namespace Raytracer::plugin
