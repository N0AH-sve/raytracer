/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** TranslationEntry
*/

#include "Translation.hpp"

extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::Translation();
}
}