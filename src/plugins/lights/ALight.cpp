#include "ALight.hpp"

namespace Raytracer::plugin {

    ALight::ALight(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &light : data.parameters)
            for (const auto &param : light.parameters)
                if (param.name == "intensity")
                    _light_intensity = std::get<double>(param.value);
    }

    bool ALight::castsShadows() const {
        return true;
    }

} // namespace Raytracer::plugin