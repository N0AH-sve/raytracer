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
        constexpr double epsilon = 1e-8;
        if (dist <= epsilon)
            return {math::Vec3d(), 0.0};
        return {v * (1.0 / dist), dist};
    }

    bool ALight::castsShadows() const {
        return true;
    }

    Color ALight::diffuse(const LightSample &s, const math::Vec3d &normal,
                          const Color &matColor) const {
        if (!s.valid)
            return {0, 0, 0};
        double dot = s.direction.dot(normal);
        if (dot <= 0.0)
            return {0, 0, 0};
        return matColor * color() * (s.intensity * dot);
    }

    Color ALight::specular(const LightSample &s, const math::Vec3d &normal,
                           const math::Vec3d &viewDir, double shininess) const {
        if (!s.valid || s.direction.dot(normal) <= 0.0)
            return {0, 0, 0};
        auto halfVec = (s.direction + viewDir).normalized();
        double spec = std::pow(std::max(halfVec.dot(normal), 0.0), shininess);
        return color() * (spec * s.intensity);
    }

    Color ALight::diffuse(const math::Vec3d &point, const math::Vec3d &normal,
                          const Color &matColor) const {
        return diffuse(sample(point), normal, matColor);
    }

    Color ALight::specular(const math::Vec3d &point, const math::Vec3d &normal,
                           const math::Vec3d &viewDir, double shininess) const {
        return specular(sample(point), normal, viewDir, shininess);
    }

    Color ALight::shade(const LightSample &s, const math::Vec3d &normal, const Color &matColor,
                        const math::Vec3d &viewDir, double shininess) const {
        Color result = diffuse(s, normal, matColor);
        if (shininess > 0.0)
            result = result + specular(s, normal, viewDir, shininess);
        return result;
    }

    Color ALight::evaluate(const math::Vec3d &point, const math::Vec3d &normal,
                           const Color &matColor, const math::Vec3d &viewDir,
                           double shininess, const ShadowFn &shadowFn) const {
        Color result = ambientTerm(point, normal, matColor, shadowFn);
        auto s = sample(point);
        double shadowFactor = (s.valid && castsShadows()) ? shadowFn(s.direction, s.distance) : 0.0;
        if (shadowFactor >= 1.0)
            return result;
        return result + shade(s, normal, matColor, viewDir, shininess) * (1.0 - shadowFactor);
    }

} // namespace Raytracer::plugin
