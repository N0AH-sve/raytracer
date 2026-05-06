#include "ALight.hpp"
#include <algorithm>
#include <cmath>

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

    ALight::ToLightVec ALight::toLight(const math::Vec3d &point) const {
        auto v = pos() - point;
        double dist = v.length();
        return {v * (1.0 / dist), dist};
    }

    bool ALight::castsShadows() const {
        return true;
    }

    Color ALight::diffuse(const math::Vec3d &point, const math::Vec3d &normal,
                          const Color &matColor) const {
        auto s = sample(point);
        if (!s.valid)
            return {0, 0, 0};
        double dot = s.direction.dot(normal);
        if (dot <= 0.0)
            return {0, 0, 0};
        return matColor * color() * (s.intensity * dot);
    }

    Color ALight::specular(const math::Vec3d &point, const math::Vec3d &normal,
                           const math::Vec3d &viewDir, double shininess) const {
        auto s = sample(point);
        if (!s.valid || s.direction.dot(normal) <= 0.0)
            return {0, 0, 0};
        auto halfVec = (s.direction + viewDir).normalized();
        double spec = std::pow(std::max(halfVec.dot(normal), 0.0), shininess);
        uint8_t v = static_cast<uint8_t>(std::min(spec * s.intensity * 255.0, 255.0));
        return Color{v, v, v};
    }

    Color ALight::shade(const LightSample &s, const math::Vec3d &normal, const Color &matColor,
                        const math::Vec3d &viewDir, double shininess) const {
        if (!s.valid)
            return {0, 0, 0};
        double dot = s.direction.dot(normal);
        if (dot <= 0.0)
            return {0, 0, 0};
        Color result = matColor * color() * (s.intensity * dot);
        if (shininess > 0.0) {
            auto halfVec = (s.direction + viewDir).normalized();
            double spec = std::pow(std::max(halfVec.dot(normal), 0.0), shininess);
            uint8_t v = static_cast<uint8_t>(std::min(spec * s.intensity * 255.0, 255.0));
            result = result + Color{v, v, v};
        }
        return result;
    }

} // namespace Raytracer::plugin