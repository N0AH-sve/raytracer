/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_core
*/

#include <criterion/criterion.h>
#include "Core.hpp"

std::string filePath2 = "tests/scenes_tests/test.cfg";
std::string arg = "./raytracer";

Test (Core, handleArgs) {
    const char *av[] = {arg.c_str(), filePath2.c_str()};
    Raytracer::Core core(2, av);
    cr_assert_eq(core.run(), 0);
}

Test (Core, handleArgsNoFile) {
    try {
        const char *av[] = {arg.c_str()};
        Raytracer::Core core(1, av);
        cr_assert_eq(core.run(), 84);
    } catch (const std::exception &e) {
        std::string errorMsg = "Failed to run Core: " + std::string(e.what());
        cr_assert(false, "%s", errorMsg.c_str());
    }
}

Test (Core, handleArgsHelp) {
    try {
        const char *av[] = {arg.c_str(), "--help"};
        Raytracer::Core core(2, av);
        cr_assert_eq(core.run(), 0);
    } catch (const std::exception &e) {
        std::string errorMsg = "Failed to run Core: " + std::string(e.what());
        cr_assert(false, "%s", errorMsg.c_str());
    }
}