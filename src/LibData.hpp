/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** LibData
*/

#pragma once

#include "utils/RawValue.hpp"
#include <libconfig.h++>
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

        Data<utils::RawValue> parseData(const libconfig::Setting &setting);
        Data<utils::RawValue> &data() { return _data; }
        void setData(const Data<utils::RawValue> &data) { _data = data; }

    protected:
    private:
        std::string safeName(const libconfig::Setting &setting);
        Data<utils::RawValue> _data;
    };
} // namespace Raytracer::data