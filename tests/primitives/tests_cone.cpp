/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** tests_cone
*/

#include "math/Matrix.hpp"
#include "math/Ray.hpp"
#include "parsing/FileParsing.hpp"
#include "plugins/primitives/PrimitivesPlugin.hpp"
#include "plugins/primitives/SceneObject.hpp"
#include "plugins/primitives/materials/flat_color/FlatColor.hpp"
#include "plugins/primitives/shapes/Cone/Cone.hpp"
#include "raytrace/HitRecord.hpp"
#include <criterion/criterion.h>
#include <limits>

Test(cone, create_cone) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    cr_assert(primitives.size() > 0);
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    cr_assert(dynamic_cast<Raytracer::plugin::Cone *>(so->shape()) != nullptr);
}

Test(cone, cone_parameters) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(0).get());
    auto cone = dynamic_cast<Raytracer::plugin::Cone *>(so->shape());
    auto material = dynamic_cast<const Raytracer::plugin::FlatColor *>(so->material());
    cr_assert(cone != nullptr);
    cr_assert_eq(cone->pos().data[0][0], 60.0);
    cr_assert_eq(cone->pos().data[1][0], 5.0);
    cr_assert_eq(cone->pos().data[2][0], 40.0);
    cr_assert_eq(material->color().r(), 255);
    cr_assert_eq(material->color().g(), 64);
    cr_assert_eq(material->color().b(), 64);
    cr_assert_eq(cone->radius(), 25.0);
    cr_assert_eq(cone->height(), 50.0);
}

Test(cone, cone_hit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(2).get());
    auto cone = dynamic_cast<Raytracer::plugin::Cone *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cone->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0);
}

Test(cone, cone_hit_near_epsilon_limit) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(2).get());
    auto cone = dynamic_cast<Raytracer::plugin::Cone *>(so->shape());

    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{9000.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cone->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    cr_assert(hit);
    cr_assert(rec.t > 0.001);
}

Test(cone, cone_hit_base) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(2).get());
    auto cone = dynamic_cast<Raytracer::plugin::Cone *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {-40.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{0.0}, {1.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    bool hit = cone->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);

    cr_assert(hit);
    cr_assert_float_eq(rec.t, 30.0, 0.000001);
    cr_assert(rec.frontFace);
    cr_assert_float_eq(rec.normal.data[0][0], 0.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[1][0], -1.0, 0.000001);
    cr_assert_float_eq(rec.normal.data[2][0], 0.0, 0.000001);
}

Test(cone, cone_get_normal) {
    auto libData = Raytracer::data::FileParsing("tests/scenes_tests/cone.cfg").parseFile();
    Raytracer::plugin::PrimitivesPlugin plugin;

    auto primitives = plugin.create(libData.at(1));
    auto so = dynamic_cast<Raytracer::plugin::SceneObject *>(primitives.at(2).get());
    auto cone = dynamic_cast<Raytracer::plugin::Cone *>(so->shape());
    auto Point = Raytracer::math::Matrix<double, 4, 1>{{{{0.0}, {0.0}, {0.0}}}};
    auto Direction = Raytracer::math::Matrix<double, 3, 1>{{{{100.0}, {0.0}, {0.0}}}};
    Raytracer::math::Ray3d ray(Point, Direction);
    Raytracer::HitRecord rec;
    cone->hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec);
    // Recover outward normal regardless of which side the ray hit from
    auto outward = rec.frontFace ? rec.normal : -rec.normal;
    cr_assert_float_eq(outward.data[0][0], 0.894427190999916, 0.000001);
    cr_assert_float_eq(outward.data[1][0], 0.447213595999916, 0.000001);
    cr_assert_float_eq(outward.data[2][0], 0.0, 0.000001);
}
