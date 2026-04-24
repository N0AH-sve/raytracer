/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Camera
*/

#include "Camera.hpp"

namespace Raytracer::plugin {
    void Camera::setResolution(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "width") {
                _resolution.first = std::get<int>(param.value);
            } else if (param.name == "height") {
                _resolution.second = std::get<int>(param.value);
            }
        }
    }

    void Camera::setRotation(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                _rotation.data[0][0] = std::get<double>(param.value);
            } else if (param.name == "y") {
                _rotation.data[1][0] = std::get<double>(param.value);
            } else if (param.name == "z") {
                _rotation.data[2][0] = std::get<double>(param.value);
            }
        }
    }

    Camera::Camera(data::LibData &libData) {
        auto data = libData.data();
        for (const auto &cameraData : data.parameters) {
            if (cameraData.name == "pos") {
                setPos(cameraData);
            } else if (cameraData.name == "rotation") {
                setRotation(cameraData);
            } else if (cameraData.name == "resolution") {
                setResolution(cameraData);
            } else if (cameraData.name == "fieldOfView") {
                _fov = std::get<double>(cameraData.value);
            } else if (cameraData.name == "color") {
                setColor(cameraData);
            } else if (cameraData.name == "dir") {
                setDir(cameraData);
            }
        }
    }
}