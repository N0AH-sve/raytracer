/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** LibData
*/

#include "parsing/LibData.hpp"
#include "exception/InvalidFile.hpp"
#include <libconfig.h++>
#include <string>
#include <variant>

namespace Raytracer::data {
    std::string LibData::safeName(const libconfig::Setting &setting) {
        const char *name = setting.getName();

        return name ? name : "";
    }

    void LibData::parseGroup(const libconfig::Setting &setting, Data<utils::RawValue> &data) {
        data.value = std::monostate{};
        for (int i = 0; i < setting.getLength(); i++) {
            data.parameters.push_back(parseData(setting[i]));
        }
    }

    void LibData::parseInt(const libconfig::Setting &setting, Data<utils::RawValue> &data) {
        data.value = static_cast<int>(setting);
    }

    void LibData::parseFloat(const libconfig::Setting &setting, Data<utils::RawValue> &data) {
        data.value = static_cast<double>(setting);
    }

    void LibData::parseString(const libconfig::Setting &setting, Data<utils::RawValue> &data) {
        data.value = std::string(static_cast<const char *>(setting));
    }

    LibData::Data<utils::RawValue> LibData::parseData(const libconfig::Setting &setting) {
        Data<utils::RawValue> data;
        data.name = safeName(setting);

        auto it = _parsers.find(setting.getType());
        if (it != _parsers.end()) {
            it->second(setting, data);
        } else {
            throw exception::InvalidFile("Unsupported setting type: " + std::to_string(setting.getType()));
        }
        return data;
    }
} // namespace Raytracer::data