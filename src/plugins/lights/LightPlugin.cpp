//
// Created by noah on 24/04/2026.
//

#include "LightPlugin.hpp"

namespace Raytracer::plugin {

    void LightPlugin::create(data::LibData &libData) {
        _facto.registerCreator("directional",
            [](data::LibData::Data<utils::RawValue> &data) {
                return std::make_unique<DirectionalLight>(data);
            }
        );
        _facto.registerCreator("point",
            [](data::LibData::Data<utils::RawValue> &data) {
                return std::make_unique<PointLight>(data);
            }
        );
        _facto.registerCreator("ambient",
            [](data::LibData::Data<utils::RawValue> &data) {
                return std::make_unique<AmbientLight>(data);
            }
        );
    }
} // namespace Raytracer::plugin

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::LightPlugin();
}
}
