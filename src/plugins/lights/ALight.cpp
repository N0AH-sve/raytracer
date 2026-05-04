#include "ALight.hpp"

namespace Raytracer::plugin {

    ALight::ALight(data::LibData::Data<utils::RawValue> &data) {
        if (std::holds_alternative<double>(data.value))
            _light_intensity = std::get<double>(data.value);
        setPos(data);
    }

    void ALight::parseParams(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            auto it = _setters.find(param.name);
            if (it != _setters.end())
                it->second(param);
        }
    }

    bool ALight::castsShadows() const {
        return true;
    }

} // namespace Raytracer::plugin