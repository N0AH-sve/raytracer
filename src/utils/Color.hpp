/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Color
*/

#pragma once
#include "parsing/LibData.hpp"
#include "utils/FuncObject.hpp"
#include <algorithm>
#include <cstdint>

namespace Raytracer {
    class Color {
    public:
        Color() = default;
        Color(uint8_t r, uint8_t g, uint8_t b) : _r(r), _g(g), _b(b) {}
        Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) : _r(r), _g(g), _b(b), _a(a) {}
        ~Color() = default;

        void setColor(uint8_t r, uint8_t g, uint8_t b) {
            _r = r;
            _g = g;
            _b = b;
        }
        void setColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
            _r = r;
            _g = g;
            _b = b;
            _a = a;
        }
        bool checkColor(const data::LibData::Data<utils::RawValue> &data);
        void setColor(const data::LibData::Data<utils::RawValue> &data);

        void setColor_r(uint8_t r) { _r = r; }
        void setColor_g(uint8_t g) { _g = g; }
        void setColor_b(uint8_t b) { _b = b; }
        void setColor_a(uint8_t a) { _a = a; }

        [[nodiscard]] uint8_t r() const { return _r; }
        [[nodiscard]] uint8_t g() const { return _g; }
        [[nodiscard]] uint8_t b() const { return _b; }
        [[nodiscard]] uint8_t a() const { return _a; }

        Color operator*(double x) const {
            double new_r = _r * x;
            double new_g = _g * x;
            double new_b = _b * x;
            double new_a = _a * x;

            return Color(static_cast<uint8_t>(std::min(255.0, std::max(0.0, new_r))),
                         static_cast<uint8_t>(std::min(255.0, std::max(0.0, new_g))),
                         static_cast<uint8_t>(std::min(255.0, std::max(0.0, new_b))),
                         static_cast<uint8_t>(std::min(255.0, std::max(0.0, new_a))));
        }

        Color operator/(int n) const {
            if (n == 0)
                return Color{0, 0, 0, 255};
            return Color(static_cast<uint8_t>(std::clamp(static_cast<int>(_r) / n, 0, 255)),
                         static_cast<uint8_t>(std::clamp(static_cast<int>(_g) / n, 0, 255)),
                         static_cast<uint8_t>(std::clamp(static_cast<int>(_b) / n, 0, 255)));
        }

        Color operator+(const Color &other) const {
            return Color(static_cast<uint8_t>(std::min(255, static_cast<int>(_r) + other._r)),
                         static_cast<uint8_t>(std::min(255, static_cast<int>(_g) + other._g)),
                         static_cast<uint8_t>(std::min(255, static_cast<int>(_b) + other._b)));
        }

        Color operator*(const Color &other) const {
            return Color(static_cast<uint8_t>((static_cast<uint16_t>(_r) * other._r) / 255),
                         static_cast<uint8_t>((static_cast<uint16_t>(_g) * other._g) / 255),
                         static_cast<uint8_t>((static_cast<uint16_t>(_b) * other._b) / 255),
                         static_cast<uint8_t>((static_cast<uint16_t>(_a) * other._a) / 255));
        }

    private:
        std::unordered_map<std::string, utils::FuncObject> _colorMap = {
            {"r",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setColor_r(static_cast<uint8_t>(std::get<int>(data.value)));
             }},
            {"g",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setColor_g(static_cast<uint8_t>(std::get<int>(data.value)));
             }},
            {"b",
             [this](const data::LibData::Data<utils::RawValue> &data) {
                 setColor_b(static_cast<uint8_t>(std::get<int>(data.value)));
             }},
            {"a", [this](const data::LibData::Data<utils::RawValue> &data) {
                 setColor_a(static_cast<uint8_t>(std::get<int>(data.value)));
             }}};
        uint8_t _r = 0;
        uint8_t _g = 0;
        uint8_t _b = 0;
        uint8_t _a = 255;
    };
} // namespace Raytracer