/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Camera
*/

#pragma once
#include "IObject.hpp"
#include "Render.hpp"
#include "exception/FailedRender.hpp"
#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "plugins/camera/OriginPOV.hpp"
#include "plugins/camera/Screen.hpp"
#include "raytrace/HitRecord.hpp"
#include "utils/Color.hpp"
#include <optional>
#include <vector>

namespace Raytracer {
    class Camera {
    public:
        using ObjectList = std::vector<IObject *>;
        using LightList = std::vector<IObject *>;
        Camera(plugin::OriginPOV &, plugin::Screen &);
        ~Camera() = default;

        const plugin::OriginPOV &origin() const;
        const plugin::Screen &screen() const;

        [[nodiscard]] std::pair<int, int> resolution() const;
        [[nodiscard]] math::Matrix<double, 3, 1> rotation() const;
        [[nodiscard]] double fov() const;
        [[nodiscard]] Color rayAt(int x, int y, const ObjectList &, const LightList &) const;
        [[nodiscard]] const std::vector<Color> compute(const ObjectList &, const LightList &) const;
        void render(const ObjectList &, const LightList &) const;

    private:
        [[nodiscard]] math::Ray3d buildRay(int x, int y) const;
        [[nodiscard]] std::optional<HitRecord> intersect(const math::Ray3d &ray, const ObjectList &objects) const;
        [[nodiscard]] bool inShadow(const math::Vec3d &point, const math::Vec3d &lightPos, const ObjectList &objects) const;
        [[nodiscard]] Color shade(const std::optional<HitRecord> &hit, const ObjectList &objects, const LightList &lights) const;

        std::reference_wrapper<plugin::OriginPOV> _origin;
        std::reference_wrapper<plugin::Screen> _screen;
        Render _renderer;
    };
} // namespace Raytracer
