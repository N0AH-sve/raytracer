/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MetallicEntry
*/

#include "Metallic.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Metallic();
}
}
