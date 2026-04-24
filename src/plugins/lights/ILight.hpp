#pragma once
#include "../IPlugin.hpp"

namespace Raytracer::plugin {
    class ILight : public IPlugin {
    public:
        virtual ILight() = default;
        virtual ~ILight() = default;

        void create(data::LibData &_libData) override;

    protected:
    private:
    };
} // namespace Raytracer::plugin