/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** File
*/

#pragma once

#include "Camera.hpp"
#include <memory>
#include <string>
#include <vector>
#include "plugins/Plugins.hpp"
#include "raytrace/IAccelerator.hpp"

namespace Raytracer::utils {
    class File {
        public:
            File(const std::string &scene);
            ~File() = default;
            std::shared_ptr<Camera> camera() const { return _camera; }

        protected:
        private:
            std::unique_ptr<plugin::Plugins> _plugins;
            std::unique_ptr<IAccelerator> _accelerator;
            std::shared_ptr<Camera> _camera;
            std::vector<data::LibData> _libDataList;
            void setupCamera();
            void setupRenderer();
            Camera::ObjectList getSceneObjects() const;
            Camera::LightList getLights() const;
    };
}
