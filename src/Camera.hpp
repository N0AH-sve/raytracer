/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Camera
*/

#pragma once
#include "Render.hpp"
#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "plugins/camera/OriginPOV.hpp"
#include "plugins/camera/Screen.hpp"
#include "raytrace/IAccelerator.hpp"
#include "raytrace/IIntegrator.hpp"
#include "utils/Color.hpp"
#include <algorithm>
#include <memory>
#include <optional>
#include <random>
#include <thread>
#include <vector>

namespace Raytracer {
    class Camera {
    public:
        using ObjectList = std::vector<IObject *>;
        using LightList = IIntegrator::LightList;

        Camera(plugin::OriginPOV &, plugin::Screen &, const IAccelerator &, LightList);
        ~Camera() = default;

        const plugin::OriginPOV &origin() const;
        const plugin::Screen &screen() const;

        [[nodiscard]] std::pair<int, int> resolution() const;
        [[nodiscard]] math::Matrix<double, 3, 1> rotation() const;
        [[nodiscard]] double fov() const;

        void setIntegrator(std::unique_ptr<IIntegrator> integrator) {
            _integrator = std::move(integrator);
        }
        void setSamplesPerPixel(int n) {
            if (n <= 0)
                throw std::invalid_argument("Samples per pixel must be positive");
            _samplesPerPixel = n;
        }
        void setMaxDepth(int d) { _maxDepth = d; }
        void setThreadCount(unsigned n) { _threadCount = std::max(1u, n); }
        unsigned threadCount() const { return _threadCount; }
        void setResolution(int width, int height) {
            _resolutionOverride = {std::max(1, width), std::max(1, height)};
        }
        void clearResolutionOverride() { _resolutionOverride.reset(); }

        Render renderer() const { return _renderer; }
        void prepareFrame() const;
        [[nodiscard]] Color computePixel(int x, int y, std::mt19937 &rng) const;
        [[nodiscard]] std::vector<Color> compute() const;
        void render() const;

        const LightList &lights() const { return _lights; }
        const IAccelerator &accelerator() const { return _accelerator; }
        unsigned threads() const { return _threadCount; }

    private:
        struct CameraFrame {
            math::Vec3d u, v, w;
            math::Matrix<double, 4, 1> origin;
            double tanHalfFov{0.0};
            double aspect{1.0};
            int width{0};
            int height{0};
        };

        [[nodiscard]] math::Ray3d buildRay(double x, double y) const;

        std::reference_wrapper<plugin::OriginPOV> _origin;
        std::reference_wrapper<plugin::Screen> _screen;
        const IAccelerator &_accelerator;
        LightList _lights;
        Render _renderer;
        std::unique_ptr<IIntegrator> _integrator;
        int _samplesPerPixel{1};
        int _maxDepth{10};
        unsigned _threadCount{std::max(1u, std::thread::hardware_concurrency())};
        std::optional<std::pair<int, int>> _resolutionOverride;
        mutable CameraFrame _frame;
    };
} // namespace Raytracer
