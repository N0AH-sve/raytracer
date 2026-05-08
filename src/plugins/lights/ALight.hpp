#pragma once
#include "plugins/lights/ILight.hpp"
#include "utils/FuncObject.hpp"
#include <map>
#include <string>

namespace Raytracer::plugin {

    class ALight : public ILight {
    public:
        ALight(data::LibData::Data<utils::RawValue> &data);

        [[nodiscard]] bool castsShadows() const override;

    protected:
        void parseParams(const data::LibData::Data<utils::RawValue> &data);

        std::map<std::string, utils::FuncObject> _setters = {
            {"pos", [this](const data::LibData::Data<utils::RawValue> &d) { setPos(d); }},
            {"dir", [this](const data::LibData::Data<utils::RawValue> &d) { setDir(d); }},
            {"intensity",
             [this](const data::LibData::Data<utils::RawValue> &d) {
                 if (std::holds_alternative<double>(d.value))
                     _light_intensity = std::get<double>(d.value);
             }},
        };
    };

} // namespace Raytracer::plugin
