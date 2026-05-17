/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Primitives
*/

#include "PrimitivesPlugin.hpp"
#include "IObject.hpp"
#include "parsing/LibData.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/ADecorator.hpp"
#include <memory>
#include <utility>
#include <vector>

namespace Raytracer::plugin {
    std::vector<std::unique_ptr<IObject>> PrimitivesPlugin::create(data::LibData &_libData) {
        std::vector<std::unique_ptr<IObject>> objects;
        Models models;
        for (auto &param : _libData.data().parameters) {
            for (auto &object : param.parameters) {
                std::unique_ptr<SceneObject> sceneObject = std::make_unique<SceneObject>();
                if (_ShapePlugin.pluginInfos().find(param.name) == _ShapePlugin.pluginInfos().end())
                    continue;
                data::LibData objectLibData;
                objectLibData.setData(object);
                _ShapePlugin.createObjectsFromLibDataAs(param.name, objectLibData);
                sceneObject->setShape(std::move(_ShapePlugin.pluginInfos().at(param.name).objects.back()));
                createMaterialsFromLibData(objectLibData, sceneObject);
                createTransformationsFromLibData(objectLibData, sceneObject, models);
                objects.push_back(std::move(sceneObject));
            }
        }

        return objects;
    }

    void PrimitivesPlugin::createMaterialsFromLibData(data::LibData libData,
                                                      std::unique_ptr<SceneObject> &sceneObject) {
        std::vector<std::unique_ptr<IMaterial>> mats;
        for (auto &param : libData.data().parameters) {
            if (param.name != "material")
                continue;
            for (auto &matParam : param.parameters) {
                if (_MaterialPlugin.pluginInfos().find(matParam.name) == _MaterialPlugin.pluginInfos().end())
                    continue;
                data::LibData materialLibData;
                materialLibData.setData(matParam);
                _MaterialPlugin.addObjectsFromLibData(materialLibData);
                auto &materialObject = _MaterialPlugin.pluginInfos().at(matParam.name).objects.back();
                if (dynamic_cast<IMaterial *>(materialObject.get()))
                    mats.push_back(std::unique_ptr<IMaterial>(static_cast<IMaterial *>(materialObject.release())));
            }
        }
        if (mats.empty())
            return;
        std::unique_ptr<IMaterial> chain = std::move(mats[0]);
        for (std::size_t i = 1; i < mats.size(); ++i) {
            if (auto *dec = dynamic_cast<ADecorator *>(mats[i].get())) {
                dec->setInner(std::move(chain));
                chain = std::move(mats[i]);
            }
        }
        sceneObject->setMaterial(std::move(chain));
    }

    void PrimitivesPlugin::createTransformationsFromLibData(data::LibData libData,
                                                            std::unique_ptr<SceneObject> &sceneObject,
                                                            Models &models) {
        TransformMatrix combined = TransformMatrix::identity();
        bool hasAny = false;
        for (auto &param : libData.data().parameters) {
            if (param.name != "transformation")
                continue;
            for (auto &transParam : param.parameters) {
                if (_TransformationPlugin.pluginInfos().find(transParam.name) ==
                        _TransformationPlugin.pluginInfos().end() &&
                    !models.handleIfModel(transParam, combined)) {
                    TransformMatrix blockMatrix = TransformMatrix::identity();
                    for (auto &inner : transParam.parameters) {
                        if (models.handleIfModel(inner, blockMatrix))
                            continue;
                        if (_TransformationPlugin.pluginInfos().find(inner.name) ==
                            _TransformationPlugin.pluginInfos().end())
                            continue;
                        data::LibData lib;
                        lib.setData(inner);
                        _TransformationPlugin.createObjectsFromLibDataAs(inner.name, lib);
                        auto &obj = _TransformationPlugin.pluginInfos().at(inner.name).objects.back();
                        if (auto *t = dynamic_cast<ITransformation *>(obj.get())) {
                            blockMatrix = t->getMatrix() * blockMatrix;
                            hasAny = true;
                        }
                    }
                    combined = blockMatrix * combined;
                    continue;
                }
                if (models.handleIfModel(transParam, combined))
                    continue;
                data::LibData lib;
                lib.setData(transParam);
                _TransformationPlugin.createObjectsFromLibDataAs(transParam.name, lib);
                auto &obj = _TransformationPlugin.pluginInfos().at(transParam.name).objects.back();
                if (auto *t = dynamic_cast<ITransformation *>(obj.get())) {
                    combined = t->getMatrix() * combined;
                    hasAny = true;
                }
            }
        }
        if (hasAny && sceneObject->shape())
            sceneObject->shape()->bakeTransformation(combined);
    }
} // namespace Raytracer::plugin
