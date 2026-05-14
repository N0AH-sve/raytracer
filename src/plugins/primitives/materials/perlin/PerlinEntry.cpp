/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PerlinEntry
*/

#include "Perlin.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Perlin();
}
}
