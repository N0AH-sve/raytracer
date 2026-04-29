#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class ALight : public ILight {
    public:
        [[nodiscard]] bool castsShadows() const override { return true; }
    private:
    };

} // namespace Raytracer::plugin
