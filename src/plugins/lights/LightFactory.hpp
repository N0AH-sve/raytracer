#pragma once
#include "ILight.hpp"
#include "parsing/LibData.hpp"
#include "utils/RawValue.hpp"
#include <functional>
#include <map>
#include <memory>

namespace Raytracer::plugin {

    class LightFactory {
    public:
        LightFactory();
        [[nodiscard]] std::unique_ptr<ILight> create(const std::string &name,
                                                     data::LibData::Data<utils::RawValue> &data) const {
            if (_creators.contains(name)) {
                return _creators.at(name)(data);
            }
            return nullptr;
        }

    private:
        std::map<std::string, std::function<std::unique_ptr<ILight>(data::LibData::Data<utils::RawValue> &)>> _creators;
    };
}; // namespace Raytracer::plugin
