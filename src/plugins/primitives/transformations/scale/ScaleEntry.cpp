/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ScaleEntry
*/

#include "Scale.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Scale();
}
}