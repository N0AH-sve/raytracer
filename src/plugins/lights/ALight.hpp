#pragma once
#include "math/Matrix.hpp"
#include "utils/Color.hpp"

#include <string>

namespace Raytracer::plugin {

    class ALight {
    public:
        [[nodiscard]] Color getColor();
        [[nodiscard]] math::Matrix<double, 3, 1> getPosition();
        [[nodiscard]] std::uint8_t getIntensity();
        [[nodiscard]] std::uint8_t getDiffuse();

        void setColor(std::uint8_t r, std::uint8_t g, std::uint8_t b);
        void setPosition(math::Matrix<double, 3, 1> position);
        void setIntensity(std::uint8_t intensity);
        void setDiffuse(std::uint8_t diffuse);


        
    private:
        Color _color{0, 0, 0};
        math::Matrix<double, 3, 1> _pos{{{{0.0}, {0.0}, {0.0}}}};
        std::uint8_t _intensity{100};
        std::uint8_t _diffuse{0};
    };

}; // namespace Raytracer::plugin
