/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** RefractionEntry
*/

#include "Refraction.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Refraction();
}
}
