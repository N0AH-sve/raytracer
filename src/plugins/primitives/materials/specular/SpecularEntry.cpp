/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SpecularEntry
*/

#include "Specular.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Specular();
}
}
