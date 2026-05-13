/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ReflectionEntry
*/

#include "Reflection.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Reflection();
}
}
