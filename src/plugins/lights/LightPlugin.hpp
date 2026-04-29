#pragma once
#include "ILight.hpp"
#include "IObject.hpp"
#include "LightFactory.hpp"
#include "plugins/IPlugin.hpp"

namespace Raytracer::plugin {

    class LightPlugin : public IPlugin {
    public:
        LightPlugin() = default;
        ~LightPlugin() override = default;
        std::vector<std::unique_ptr<IObject>> create(data::LibData &_libData) override;

    protected:
    private:
        LightFactory _facto;
    };

} // namespace Raytracer::plugin