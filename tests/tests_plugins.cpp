/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** test_plugins
*/

#include "parsing/FileParsing.hpp"
#include "plugins/Plugins.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/shapes/Cone/Cone.hpp"
#include <criterion/criterion.h>

Test(plugins, load_plugins) {
    std::vector<Raytracer::data::LibData> libDataList;
    Raytracer::plugin::Plugins plugins("./plugins", "tests/scenes_tests/cone.cfg", libDataList);
    cr_assert(plugins.pluginInfos().size() > 0);
}

Test(plugins, create_objects_from_plugins) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::Plugins plugins("./plugins", "tests/scenes_tests/cone.cfg", libData);

    for (auto &data : libData) {
        plugins.addObjectsFromLibData(data);
    }
    cr_assert(plugins.pluginInfos().size() > 0);
    auto so =
        dynamic_cast<Raytracer::plugin::SceneObject *>(plugins.pluginInfos().at("primitives").objects.at(0).get());
    cr_assert(dynamic_cast<Raytracer::plugin::Cone *>(so->shape()) != nullptr);
}

Test(plugins, plugin_names) {
    Raytracer::plugin::Plugins plugins("./plugins");
    auto &info = plugins.pluginInfos();
    cr_assert(info.find("primitives") != info.end());
    cr_assert(info.find("lights") != info.end());
}

Test(plugins, primitives_plugin_create) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    cr_assert(dynamic_cast<Raytracer::plugin::Cone *>(so->shape()) != nullptr);
}
