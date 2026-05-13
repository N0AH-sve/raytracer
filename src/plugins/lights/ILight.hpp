/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** ILight
*/

#pragma once
#include "AObject.hpp"
#include "math/Matrix.hpp"
#include "utils/Color.hpp"
#include <functional>
#include <limits>

namespace Raytracer::plugin {

    struct LightSample {
        math::Vec3d direction;
        double distance;
        double intensity;
        bool valid;
    };

    class ILight : public AObject {
    public:
        using ShadowFn = std::function<double(const math::Vec3d &dir, double dist)>;

        virtual ~ILight() = default;

        virtual bool castsShadows() const = 0;
        virtual LightSample sample(const math::Vec3d &point) const {
            return {math::Vec3d{}, 0.0, 0.0, false};
        }

        // full Phong contribution for one light at a hit point
        virtual Color evaluate(const math::Vec3d &point, const math::Vec3d &normal,
                               const Color &matColor, const math::Vec3d &viewDir,
                               double shininess, const ShadowFn &shadowFn) const { return {0, 0, 0}; }

        // Phong ambient - constant
        virtual Color ambient(const Color &matColor) const { return {0, 0, 0}; }
        // Override to replace the ambient term
        virtual Color ambientTerm(const math::Vec3d &, const math::Vec3d &,
                                  const Color &matColor, const ShadowFn &) const {
            return ambient(matColor);
        }
        // Phong diffuse - Lambert: kd * (N·L) * matColor
        virtual Color diffuse(const math::Vec3d &point, const math::Vec3d &normal,
                              const Color &matColor) const { return {0, 0, 0}; }
        // Phong specular - Blinn-Phong: ks * (H·N)^shininess
        virtual Color specular(const math::Vec3d &point, const math::Vec3d &normal,
                               const math::Vec3d &viewDir, double shininess) const { return {0, 0, 0}; }
        // combined diffuse+specular from a pre-computed sample
        virtual Color shade(const LightSample &s, const math::Vec3d &normal, const Color &matColor,
                            const math::Vec3d &viewDir, double shininess) const { return {0, 0, 0}; }

    protected:
        double _light_intensity{1.0};
    };

} // namespace Raytracer::plugin
