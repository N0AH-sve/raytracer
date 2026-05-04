//
// Created by noah on 24/04/2026.
//

#include "LightPlugin.hpp"

namespace Raytracer::plugin {

    std::vector<std::unique_ptr<IObject>> LightPlugin::create(data::LibData &_libData) {
        auto data = _libData.data();
        std::vector<std::unique_ptr<Raytracer::IObject>> lights;
        for (auto &param : data.parameters) {
            if (!param.parameters.empty()) {
                for (auto &entry : param.parameters) {
                    auto light = _facto.create(param.name, entry);
                    if (light)
                        lights.push_back(std::move(light));
                }
            } else if (std::holds_alternative<double>(param.value)) {
                auto light = _facto.create(param.name, param);
                if (light)
                    lights.push_back(std::move(light));
            }
        }
        return lights;
    }
} // namespace Raytracer::plugin

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::LightPlugin();
}
}
