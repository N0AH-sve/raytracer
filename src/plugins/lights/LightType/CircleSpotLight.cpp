#include <cmath>
#include <numbers>

#include "CircleSpotLight.hpp"

namespace Raytracer::plugin {

    CircleSpotLight::CircleSpotLight(data::LibData::Data<utils::RawValue> &data) : ALight(data) {
        _setters.insert({"angle", [this](const data::LibData::Data<utils::RawValue> &d) {
                             if (std::holds_alternative<double>(d.value))
                                 _light_angle = std::get<double>(d.value);
                         }});
        parseParams(data);
    }

    LightSample CircleSpotLight::sample(const math::Vec3d &point) const {
        auto [toLightDir, dist] = toLight(point);
        double cone_dot = -toLightDir.dot(dir().normalized()); // angle between (light→point) and spot axis
        if (cone_dot < std::cos(_light_angle * std::numbers::pi / 180.0))
            return {toLightDir, dist, 0.0, false};
        return {toLightDir, dist, _light_intensity, true};
    }

} // namespace Raytracer::plugin