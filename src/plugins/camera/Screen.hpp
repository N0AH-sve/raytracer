/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Screen
*/

#pragma once
#include "AObject.hpp"
#include "LibData.hpp"
#include "utils/FuncObject.hpp"
#include "math/Ray.hpp"
#include "math/Ray.hpp"
#include <map>

namespace Raytracer::plugin {
    class Screen : public AObject {
    public:
        Screen() = default;
        Screen(const data::LibData::Data<utils::RawValue> &data);
        ~Screen() = default;

        void setResolution(const data::LibData::Data<utils::RawValue> &data);
        void setRotation(const data::LibData::Data<utils::RawValue> &data);
        [[nodiscard]] std::pair<int, int> resolution() const { return _resolution; }
        [[nodiscard]] math::Matrix<double, 3, 1> rotation() const { return _rotation; }
        [[nodiscard]] double fov() const { return _fov; }

    protected:
    private:
        std::map<std::string, utils::FuncObject> _setters = {
            {"pos", [this](const data::LibData::Data<utils::RawValue> &data) { setPos(data); }},
            {"color", [this](const data::LibData::Data<utils::RawValue> &data) { setColor(data); }},
            {"dir", [this](const data::LibData::Data<utils::RawValue> &data) { setDir(data); }},
            {"resolution", [this](const data::LibData::Data<utils::RawValue> &data) { setResolution(data); }},
            {"rotation", [this](const data::LibData::Data<utils::RawValue> &data) { setRotation(data); }},
            {"fieldOfView",
             [this](const data::LibData::Data<utils::RawValue> &data) { _fov = std::get<double>(data.value); }}};
        std::pair<int, int> _resolution = {800, 600};
        double _fov = 90.0;
        math::Matrix<double, 3, 1> _rotation = math::Matrix<double, 3, 1>{{{{0.0}, {0.0}, {0.0}}}};
    };
} // namespace Raytracer::plugin
