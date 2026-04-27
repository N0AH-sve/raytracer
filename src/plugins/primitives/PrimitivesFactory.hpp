/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** PrimitivesFactory
*/

#pragma once
#include "IPrimitives.hpp"
#include "LibData.hpp"
#include <map>
#include <memory>

namespace Raytracer::plugin {
    class PrimitivesFactory {
    public:
        PrimitivesFactory();
        ~PrimitivesFactory() = default;

        [[nodiscard]] std::unique_ptr<IPrimitives> create(const std::string &name,
                                                          data::LibData::Data<utils::RawValue> &data) const {
            if (_creators.find(name) != _creators.end()) {
                return _creators.at(name)(data);
            }
            return nullptr;
        }

    protected:
    private:
        std::map<std::string, std::unique_ptr<IPrimitives> (*)(data::LibData::Data<utils::RawValue> &)> _creators;
    };
} // namespace Raytracer::plugin