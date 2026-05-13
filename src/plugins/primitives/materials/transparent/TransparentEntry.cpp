/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TransparentEntry
*/

#include "Transparent.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Transparent();
}
}
