/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** test_plugins
*/

#include "FileParsing.hpp"
#include "plugins/Plugins.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/shapes/Cone/Cone.hpp"
#include <criterion/criterion.h>

Test(plugins, load_plugins) {
    Raytracer::plugin::Plugins plugins("./plugins");
    cr_assert(plugins.plugins().size() > 0);
}

Test(plugins, create_objects_from_plugins) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::Plugins plugins("./plugins");

    for (auto &data : libData) {
        plugins.createObjectsFromLibData(data);
    }
    cr_assert(plugins.objects().size() > 0);
    cr_assert(dynamic_cast<Raytracer::plugin::Cone *>(plugins.objects().at(1).at(0).get()) != nullptr);
}

Test(plugins, plugin_names) {
    Raytracer::plugin::Plugins plugins("./plugins");
    auto names = plugins.names();
    cr_assert(std::find(names.begin(), names.end(), "primitives") != names.end());
    cr_assert(std::find(names.begin(), names.end(), "lights") != names.end());
}

Test(plugins, primitives_plugin_create) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
    cr_assert(dynamic_cast<Raytracer::plugin::Cone *>(primitives.at(0).get()) != nullptr);
}