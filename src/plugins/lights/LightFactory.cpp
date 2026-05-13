//
// Created by noah on 24/04/2026.
//

#include "LightFactory.hpp"
#include "LightType/AmbientLight.hpp"
#include "LightType/AmbientOcclusionLight.hpp"
#include "LightType/CircleSpotLight.hpp"
#include "LightType/DirectionalLight.hpp"
#include "LightType/PointLight.hpp"
#include "LightType/SquareSpotLight.hpp"

namespace Raytracer::plugin {
    LightFactory::LightFactory() {
        _creators["ambient_light"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<AmbientLight>(data);
        };
        _creators["ambient"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<AmbientLight>(data);
        };
        _creators["ambient_occlusion"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<AmbientOcclusionLight>(data);
        };
        _creators["ao"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<AmbientOcclusionLight>(data);
        };
        _creators["directional_light"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<DirectionalLight>(data);
        };
        _creators["directional"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<DirectionalLight>(data);
        };
        _creators["point_light"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<PointLight>(data);
        };
        _creators["point"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<PointLight>(data);
        };
        _creators["circle_spot_light"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<CircleSpotLight>(data);
        };
        _creators["circle_spot"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<CircleSpotLight>(data);
        };
        _creators["square_spot"] = [](data::LibData::Data<utils::RawValue> &data) -> std::unique_ptr<ILight> {
            return std::make_unique<SquareSpotLight>(data);
        };
        _creators["square_spot_light"] = [](data::LibData::Data<utils::RawValue> &data) {
            return std::make_unique<SquareSpotLight>(data);
        };
    }
} // namespace Raytracer::plugin
