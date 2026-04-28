/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Color
*/

#pragma once
#include <cstdint>

namespace Raytracer {
    class Color {
    public:
        Color() = default;
        Color(uint8_t r, uint8_t g, uint8_t b) : _r(r), _g(g), _b(b) {}
        ~Color() = default;

        void setColor(uint8_t r, uint8_t g, uint8_t b) {
            _r = r;
            _g = g;
            _b = b;
        }
        void setColor_r(uint8_t r) { _r = r; }
        void setColor_g(uint8_t g) { _g = g; }
        void setColor_b(uint8_t b) { _b = b; }
        [[nodiscard]] uint8_t r() const { return _r; }
        [[nodiscard]] uint8_t g() const { return _g; }
        [[nodiscard]] uint8_t b() const { return _b; }

    private:
        uint8_t _r = 0;
        uint8_t _g = 0;
        uint8_t _b = 0;
    };
} // namespace Raytracer