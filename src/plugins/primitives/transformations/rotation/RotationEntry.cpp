/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** RotationEntry
*/

#include "Rotation.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Rotation();
}
}