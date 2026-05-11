/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** MatrixTransformationEntry
*/

#include "MatrixTransformation.hpp"
extern "C" {
Raytracer::plugin::IPlugin *myEntryPoint() {
    return new Raytracer::plugin::MatrixTransformation();
}
}