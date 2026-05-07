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

        Color evaluate(const math::Vec3d &point, const math::Vec3d &normal,
                       const Color &matColor, const math::Vec3d &viewDir,
                       double shininess, const ShadowFn &shadowFn) const override final;
        Color diffuse(const math::Vec3d &point, const math::Vec3d &normal,
                      const Color &matColor) const override final;
        Color specular(const math::Vec3d &point, const math::Vec3d &normal,
                       const math::Vec3d &viewDir, double shininess) const override final;
        Color shade(const LightSample &s, const math::Vec3d &normal, const Color &matColor,
                    const math::Vec3d &viewDir, double shininess) const override final;

        virtual LightSample sample(const math::Vec3d &point) const override = 0;

    private:
        Color diffuse(const LightSample &s, const math::Vec3d &normal, const Color &matColor) const;
        Color specular(const LightSample &s, const math::Vec3d &normal,
                       const math::Vec3d &viewDir, double shininess) const;

    protected:
        struct ToLightVec { math::Vec3d direction; double distance; };
        [[nodiscard]] ToLightVec toLight(const math::Vec3d &point) const;

        void parseParams(const data::LibData::Data<utils::RawValue> &data);

        std::map<std::string, utils::FuncObject> _setters = {
            {"pos",       [this](const data::LibData::Data<utils::RawValue> &d) { setPos(d); }},
            {"dir",       [this](const data::LibData::Data<utils::RawValue> &d) { setDir(d); }},
            {"color",     [this](const data::LibData::Data<utils::RawValue> &d) { setColor(d); }},
            {"intensity", [this](const data::LibData::Data<utils::RawValue> &d) {
                if (std::holds_alternative<double>(d.value))
                    _light_intensity = std::get<double>(d.value);
            }},
        };
    };

} // namespace Raytracer::plugin
