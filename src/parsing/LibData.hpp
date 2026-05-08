/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** LibData
*/

#pragma once

#include "utils/RawValue.hpp"
#include <functional>
#include <libconfig.h++>
#include <map>
#include <string>
#include <vector>

namespace Raytracer::data {
    class LibData {
    public:
        LibData() = default;
        ~LibData() = default;

        template <typename T>
        struct Data {
            std::string name;
            T value;
            std::vector<Data<T>> parameters;
        };

        LibData(Data<utils::RawValue> data) : _data(std::move(data)) {}
        LibData(const Data<utils::RawValue> &data) : _data(data) {}
        LibData(Data<utils::RawValue> &data) : _data(std::move(data)) {}

        using FuncData = std::function<void(const libconfig::Setting &, Data<utils::RawValue> &)>;

        Data<utils::RawValue> parseData(const libconfig::Setting &setting);
        Data<utils::RawValue> &data() { return _data; }
        const Data<utils::RawValue> &data() const { return _data; }
        void setData(const Data<utils::RawValue> &data) { _data = data; }

    protected:
    private:
        void parseInt(const libconfig::Setting &setting, Data<utils::RawValue> &data);
        void parseFloat(const libconfig::Setting &setting, Data<utils::RawValue> &data);
        void parseString(const libconfig::Setting &setting, Data<utils::RawValue> &data);
        void parseGroup(const libconfig::Setting &setting, Data<utils::RawValue> &data);
        std::map<libconfig::Setting::Type, FuncData> _parsers = {
            {libconfig::Setting::TypeInt,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseInt(setting, data); }},
            {libconfig::Setting::TypeInt64,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseInt(setting, data); }},
            {libconfig::Setting::TypeFloat,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseFloat(setting, data); }},
            {libconfig::Setting::TypeString,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseString(setting, data); }},
            {libconfig::Setting::TypeGroup,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseGroup(setting, data); }},
            {libconfig::Setting::TypeArray,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseGroup(setting, data); }},
            {libconfig::Setting::TypeList,
             [this](const libconfig::Setting &setting, Data<utils::RawValue> &data) { parseGroup(setting, data); }}};
        std::string safeName(const libconfig::Setting &setting);
        Data<utils::RawValue> _data;
    };
} // namespace Raytracer::data