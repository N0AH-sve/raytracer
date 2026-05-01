#pragma once
#include "plugins/lights/ILight.hpp"

namespace Raytracer::plugin {

    class ALight : public ILight {
    public:
        ALight(data::LibData::Data<utils::RawValue> &data);

        [[nodiscard]] bool castsShadows() const override;

    private:
    };

} // namespace Raytracer::plugin
