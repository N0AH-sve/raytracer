    /*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** PrimitivesFactory
*/

#include "PrimitivesFactory.hpp"
#include "Sphere.hpp"

namespace Raytracer::plugin {
    PrimitivesFactory::PrimitivesFactory() {
        _creators["spheres"] = [](data::LibData::Data<utils::RawValue> &data)
            -> std::unique_ptr<IPrimitives> { return std::make_unique<Sphere>(data); };
    }
}