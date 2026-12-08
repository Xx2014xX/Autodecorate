#include "Types.hpp"

namespace autodeco {

std::string_view styleSettingName(StyleId s) {
    switch (s) {
        case StyleId::Void: return "Void";
        case StyleId::Neon: return "Neon";
        case StyleId::EightBit: return "8-Bit";
        case StyleId::Lava: return "Lava";
        case StyleId::Space: return "Space";
        case StyleId::Classic: return "1.0";
        case StyleId::Cave: return "Cueva";
        case StyleId::Chaos: return "Caos";
        case StyleId::Beach: return "Beach";
    }
    return "Neon";
}

StyleId styleFromSettingName(std::string_view n) {
    for (auto s : kAllStyles)
        if (styleSettingName(s) == n) return s;
    return StyleId::Neon;
}

}  // namespace autodeco
