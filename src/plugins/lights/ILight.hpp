#pragma once
#include "../IPlugin.hpp"

namespace Raytracer::plugin {

    class ILight : public IPlugin {
    public:
        virtual ~ILight() = default;

    protected:
    private:
    };
} // namespace Raytracer::plugin