/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** CameraEntry
*/

#include "CameraPlugin.hpp"

extern "C" {
    Raytracer::plugin::IPlugin *myEntryPoint() {
        return new Raytracer::plugin::CameraPlugin();
    }
}