/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** OriginPOV
*/

#pragma once
#include "AObject.hpp"
#include "parsing/LibData.hpp"

namespace Raytracer::plugin {
    class OriginPOV : public AObject {
    public:
        OriginPOV(const data::LibData::Data<utils::RawValue> &data);
        OriginPOV() = default;
        ~OriginPOV() = default;

    private:
    };
} // namespace Raytracer::plugin
