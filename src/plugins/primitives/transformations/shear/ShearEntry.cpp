/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ShearEntry
*/

#include "Shear.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Shear();
}
}