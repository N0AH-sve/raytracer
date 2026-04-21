/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** LibData
*/

#pragma once

#include <string>
#include <vector>
#include <variant>
#include <libconfig.h++>

namespace Raytracer::data {
    class LibData {
    public:
        LibData() = default;
        ~LibData() = default;
        using RawValue = std::variant<std::monostate, int, double, std::string>;

        template <typename T>
        struct Data {
            std::string name;
            T value;
            std::vector<Data<T>> parameters;
        };

        Data<RawValue> parseData(const libconfig::Setting &setting);
        Data<RawValue> &data() { return _data; }
        void setData(const Data<RawValue> &data) { _data = data; }

    protected:
    private:
        std::string safeName(const libconfig::Setting &setting);
        Data<RawValue> _data;
    };
}