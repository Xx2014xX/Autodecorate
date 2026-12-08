#include <Geode/Geode.hpp>
#include "Types.hpp"

using namespace geode::prelude;

namespace autodeco {

Options loadDefaults() {
    auto* m = Mod::get();
    Options o;
    o.style = styleFromSettingName(m->getSettingValue<std::string>("style"));
    o.layers.background = m->getSettingValue<bool>("layer-background");
    o.layers.particles = m->getSettingValue<bool>("layer-particles");
    o.layers.effects = m->getSettingValue<bool>("layer-effects");
    o.layers.decoration = m->getSettingValue<bool>("layer-decoration");
    o.density = static_cast<float>(m->getSettingValue<double>("density"));
    o.seed = static_cast<std::uint32_t>(m->getSettingValue<int64_t>("seed"));
    return o;
}

void saveDefaults(Options const& o) {
    auto* m = Mod::get();
    m->setSettingValue<std::string>("style", std::string(styleSettingName(o.style)));
    m->setSettingValue<bool>("layer-background", o.layers.background);
    m->setSettingValue<bool>("layer-particles", o.layers.particles);
    m->setSettingValue<bool>("layer-effects", o.layers.effects);
    m->setSettingValue<bool>("layer-decoration", o.layers.decoration);
    m->setSettingValue<double>("density", static_cast<double>(o.density));
    m->setSettingValue<int64_t>("seed", static_cast<int64_t>(o.seed % 1000000u));
}

}  // namespace autodeco
