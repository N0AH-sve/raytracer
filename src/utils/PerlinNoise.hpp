/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PerlinNoise
*/

#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

namespace Raytracer::utils {

class PerlinNoise {
public:
    explicit PerlinNoise(unsigned seed = 42) {
        std::array<int, 256> base;
        std::iota(base.begin(), base.end(), 0);
        std::mt19937 rng(seed);
        std::shuffle(base.begin(), base.end(), rng);
        for (int i = 0; i < 256; ++i)
            _p[i] = _p[i + 256] = base[i];
    }

    double noise(double x, double y, double z) const {
        int xi = static_cast<int>(std::floor(x)) & 255;
        int yi = static_cast<int>(std::floor(y)) & 255;
        int zi = static_cast<int>(std::floor(z)) & 255;
        double xf = x - std::floor(x);
        double yf = y - std::floor(y);
        double zf = z - std::floor(z);
        double u = fade(xf), v = fade(yf), w = fade(zf);

        int aaa = _p[_p[_p[xi] + yi] + zi];
        int aba = _p[_p[_p[xi] + yi+1] + zi];
        int aab = _p[_p[_p[xi] + yi] + zi+1];
        int abb = _p[_p[_p[xi] + yi+1] + zi+1];
        int baa = _p[_p[_p[xi+1] + yi] + zi];
        int bba = _p[_p[_p[xi+1] + yi+1] + zi];
        int bab = _p[_p[_p[xi+1] + yi] + zi+1];
        int bbb = _p[_p[_p[xi+1] + yi+1] + zi+1];

        return lerp(w,
            lerp(v, lerp(u, grad(aaa, xf, yf,   zf  ), grad(baa, xf-1, yf, zf )),
                    lerp(u, grad(aba, xf, yf-1, zf  ), grad(bba, xf-1, yf-1, zf ))),
            lerp(v, lerp(u, grad(aab, xf, yf,   zf-1), grad(bab, xf-1, yf, zf-1)),
                    lerp(u, grad(abb, xf, yf-1, zf-1), grad(bbb, xf-1, yf-1, zf-1))));
    }

    double turbulence(double x, double y, double z,
                      int octaves = 4,
                      double persistence = 0.5,
                      double lacunarity  = 2.0) const {
        double value     = 0.0;
        double amplitude = 1.0;
        double frequency = 1.0;
        double maxValue  = 0.0;
        for (int i = 0; i < octaves; ++i) {
            value += std::abs(noise(x * frequency, y * frequency, z * frequency)) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            frequency *= lacunarity;
        }
        return value / maxValue;
    }

    double fbm(double x, double y, double z,
               int octaves = 4,
               double persistence = 0.5,
               double lacunarity  = 2.0) const {
        double value = 0.0;
        double amplitude = 1.0;
        double frequency = 1.0;
        double maxValue  = 0.0;
        for (int i = 0; i < octaves; ++i) {
            value    += noise(x * frequency, y * frequency, z * frequency) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            frequency *= lacunarity;
        }
        return value / maxValue;
    }

private:
    std::array<int, 512> _p{};

    static double fade(double t) {
        return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
    }

    static double lerp(double t, double a, double b) {
        return a + t * (b - a);
    }

    static double grad(int hash, double x, double y, double z) {
        int h = hash & 15;
        double u = h < 8 ? x : y;
        double v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
        return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
    }
};

} // namespace Raytracer::utils
