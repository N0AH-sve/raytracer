#pragma once
#include "ILight.hpp"
#include "IObject.hpp"
#include "LightFactory.hpp"
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {


    class LightPlugin : IPlugin {
    public:
        LightPlugin() = default;
        ~LightPlugin() override = default;


    protected:
    private:
        LightFactory _facto;
    };

} // namespace Raytracer::plugin