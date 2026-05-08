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
#include <random>
#include <thread>
#include <vector>

namespace Raytracer {
    class Camera {
    public:
        enum class RenderMode { Classic, PathTrace };

        using ObjectList = std::vector<IObject *>;
        using LightList = std::vector<IObject *>;
        Camera(plugin::OriginPOV &, plugin::Screen &);
        ~Camera() = default;

        const plugin::OriginPOV &origin() const;
        const plugin::Screen &screen() const;

        [[nodiscard]] std::pair<int, int> resolution() const;
        [[nodiscard]] math::Matrix<double, 3, 1> rotation() const;
        [[nodiscard]] double fov() const;
        [[nodiscard]] Color rayAt(int x, int y, const ObjectList &, const LightList &,
                                  std::mt19937 &rng) const;
        [[nodiscard]] const std::vector<Color> compute(const ObjectList &, const LightList &) const;
        void render(const ObjectList &, const LightList &) const;

        void setMode(RenderMode mode) { _mode = mode; }
        void setSamplesPerPixel(int n) {
            if (n <= 0)
                throw std::invalid_argument("Samples per pixel must be positive");
            _samplesPerPixel = n;
        }
        void setMaxDepth(int d) { _maxDepth = d; }
        void setThreadCount(unsigned n) { _numThreads = std::max(1u, n); }
        void setBackgroundColor(Color c) { _backgroundColor = c; }

    private:
        struct CameraFrame {
            math::Vec3d u, v, w;
            math::Matrix<double, 4, 1> origin;
            double tanHalfFov{0.0};
            double aspect{1.0};
            int width{0};
            int height{0};
        };

        void prepareFrame() const;
        [[nodiscard]] math::Ray3d buildRay(double x, double y) const;
        [[nodiscard]] std::optional<HitRecord> intersect(const math::Ray3d &ray, const ObjectList &objects) const;
        [[nodiscard]] bool
        inShadow(const math::Vec3d &point, const math::Vec3d &dir, double distance, const ObjectList &objects) const;
        [[nodiscard]] Color evalPhong(const math::Vec3d &point,
                                      const math::Vec3d &normal,
                                      const Color &matColor,
                                      const math::Vec3d &viewDir,
                                      double shininess,
                                      const ObjectList &objects,
                                      const LightList &lights) const;
        [[nodiscard]] Color
        shadeClassicRay(const math::Ray3d &ray, const ObjectList &objects, const LightList &lights, int depth) const;
        [[nodiscard]] Color traceRay(const math::Ray3d &ray, const ObjectList &objects,
                                     int depth, std::mt19937 &rng) const;
        [[nodiscard]] Color computePixel(int x, int y, const ObjectList &objects,
                                         const LightList &lights, std::mt19937 &rng) const;

        std::reference_wrapper<plugin::OriginPOV> _origin;
        std::reference_wrapper<plugin::Screen> _screen;
        Render _renderer;
        RenderMode _mode{RenderMode::Classic};
        int _samplesPerPixel{64};
        int _maxDepth{10};
        unsigned _numThreads{std::max(1u, std::thread::hardware_concurrency())};
        Color _backgroundColor{255, 255, 255};
        mutable CameraFrame _frame;
    };
} // namespace Raytracer
