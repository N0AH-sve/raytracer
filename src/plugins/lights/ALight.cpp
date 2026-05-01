#include "ALight.hpp"

namespace Raytracer::plugin {

    ALight::ALight(data::LibData::Data<utils::RawValue> &data) {
        setPos(data);
        if (std::holds_alternative<double>(data.value))
            _light_intensity = std::get<double>(data.value);
        for (const auto &param : data.parameters)
            if (param.name == "intensity")
                _light_intensity = std::get<double>(param.value);
    }

    bool ALight::castsShadows() const {
        return true;
    }

} // namespace Raytracer::plugin