#pragma once
#include "ILight.hpp"
#include "LightFactory.hpp"

namespace Raytracer::plugin {


    class LightPlugin : ILight {
    public:
        LightPlugin() = default;
        ~LightPlugin() override = default;

        std::vector<std::unique_ptr<IObject>> create(data::LibData &_libData) override;

    protected:
    private:
        LightFactory _facto;
    };

} // namespace Raytracer::plugin