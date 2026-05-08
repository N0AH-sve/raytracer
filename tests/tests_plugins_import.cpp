/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_plugins_import
*/

#include "exception/InvalidFile.hpp"
#include "plugins/Plugins.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/shapes/Cone/Cone.hpp"
#include "plugins/primitives/shapes/Sphere/Sphere.hpp"
#include <criterion/criterion.h>
#include <exception>
#include <string>
#include <vector>

namespace {
    void assertInvalidImportContains(const std::string &scenePath, const std::string &expectedMessage) {
        std::vector<Raytracer::data::LibData> libDataList;

        try {
            Raytracer::plugin::Plugins plugins("./plugins", scenePath, libDataList);
            (void)plugins;
            cr_assert_fail("Expected InvalidFile for scene: %s", scenePath.c_str());
        } catch (const Raytracer::exception::InvalidFile &e) {
            const std::string message = e.what();
            cr_assert(message.find(expectedMessage) != std::string::npos,
                      "Expected error containing '%s', got '%s'",
                      expectedMessage.c_str(),
                      message.c_str());
        } catch (const std::exception &e) {
            cr_assert_fail("Expected InvalidFile, got '%s'", e.what());
        }
    }
} // namespace

Test(plugins_import, imports_scene_objects_from_relative_file) {
    std::vector<Raytracer::data::LibData> libDataList;
    Raytracer::plugin::Plugins plugins("./plugins", "tests/scenes_tests/import_base.cfg", libDataList);

    auto &objects = plugins.pluginInfos().at("primitives").objects;
    cr_assert_eq(objects.size(), 2);

    auto *sphereObject = dynamic_cast<Raytracer::plugin::SceneObject *>(objects.at(0).get());
    auto *coneObject = dynamic_cast<Raytracer::plugin::SceneObject *>(objects.at(1).get());

    cr_assert_not_null(sphereObject);
    cr_assert_not_null(coneObject);
    cr_assert_not_null(dynamic_cast<Raytracer::plugin::Sphere *>(sphereObject->shape()));
    cr_assert_not_null(dynamic_cast<Raytracer::plugin::Cone *>(coneObject->shape()));
}

Test(plugins_import, throws_when_files_parameter_is_missing) {
    assertInvalidImportContains("tests/scenes_tests/import_missing_files.cfg", "'files' array is required");
}

Test(plugins_import, throws_when_import_entry_is_not_a_string) {
    assertInvalidImportContains("tests/scenes_tests/import_non_string_entry.cfg", "expected a string path");
}

Test(plugins_import, throws_when_imported_file_does_not_exist) {
    assertInvalidImportContains("tests/scenes_tests/import_missing_file.cfg", "Import file does not exist");
}

Test(plugins_import, throws_when_imported_file_has_invalid_syntax) {
    assertInvalidImportContains("tests/scenes_tests/import_invalid_child.cfg", "Failed to parse config file");
}
