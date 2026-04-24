/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Camera
*/

#pragma once
#include "LibData.hpp"
#include <utility>
#include "AObject.hpp"

namespace Raytracer::plugin {
    class Camera : public virtual AObject {
    public:
        Camera() = default;
        Camera(data::LibData &libData);
        ~Camera() = default;

        [[nodiscard]] std::pair<int, int> resolution() const { return _resolution; }
        [[nodiscard]] double fov() const { return _fov; }
        [[nodiscard]] math::Matrix<double, 3, 1> rotation() const { return _rotation; }
        void setResolution(const data::LibData::Data<utils::RawValue> &data);
        void setRotation(const data::LibData::Data<utils::RawValue> &data);
    protected:
    private:
        std::pair<int, int> _resolution = {800, 600};
        double _fov = 90.0;
        math::Matrix<double, 3, 1> _rotation = math::Matrix<double, 3, 1>{{{{0.0}, {0.0}, {0.0}}}};
    };
}