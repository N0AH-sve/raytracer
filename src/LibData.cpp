/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** LibData
*/

#include "LibData.hpp"
#include "exception/InvalidFile.hpp"
#include <libconfig.h++>
#include <string>
#include <variant>

namespace Raytracer::data {
    std::string LibData::safeName(const libconfig::Setting &setting) {
        const char *name = setting.getName();

        return name ? name : "";
    }

    LibData::Data<LibData::RawValue> LibData::parseData(const libconfig::Setting &setting) {
        Data<LibData::RawValue> data;
        data.name = safeName(setting);

        switch (setting.getType()) {
            case libconfig::Setting::TypeInt:
                data.value = static_cast<int>(setting);
                break;
            case libconfig::Setting::TypeInt64:
                data.value = static_cast<int>(setting);
                break;
            case libconfig::Setting::TypeFloat:
                data.value = static_cast<double>(setting);
                break;
            case libconfig::Setting::TypeString:
                data.value = std::string(static_cast<const char *>(setting));
                break;
            case libconfig::Setting::TypeGroup:
            case libconfig::Setting::TypeArray:
            case libconfig::Setting::TypeList:
                data.value = std::monostate{};
                for (int i = 0; i < setting.getLength(); i++) {
                    data.parameters.push_back(parseData(setting[i]));
                }
                break;
            default:
                throw exception::InvalidFile("Error: Invalid configuration file [INVALID DATA TYPE]");
        }
        return data;
    }
}