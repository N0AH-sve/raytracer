#pragma once
#include "ILight.hpp"
#include "utils/RawValue.hpp"

#include <map>

namespace Raytracer::plugin {

    class LightFactory {
    public:
        [[nodiscard]] std::unique_ptr<ILight> create(const std::string &name,
                                                     data::LibData::Data<utils::RawValue> &data) const {
            if (_creators.find(name) != _creators.end()) {
                return _creators.at(name)(data);
            }
            return nullptr;
        }

    private:
        std::map<std::string, std::unique_ptr<ILight> (*)(data::LibData::Data<utils::RawValue> &)> _creators;
    };
}; // namespace Raytracer::plugin
