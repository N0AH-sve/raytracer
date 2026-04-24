#pragma once
#include "../IPlugin.hpp"
#include "math/Matrix.hpp"

namespace Raytracer::plugin {

    class ILight : public AObject {
    public:
        virtual ~ILight() = default;
        virtual bool IsPointInLightVolume() const = 0;

    protected:
    private:
    };
} // namespace Raytracer::plugin