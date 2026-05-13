/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerboardEntry
*/

#include "Checkerboard.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Checkerboard();
}
}
