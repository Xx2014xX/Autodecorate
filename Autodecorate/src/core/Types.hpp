#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace autodeco {

enum class StyleId { Void, Neon, EightBit, Lava, Space, Classic, Cave, Chaos, Beach };

inline constexpr std::array<StyleId, 9> kAllStyles = {
    StyleId::Void,  StyleId::Neon,    StyleId::EightBit, StyleId::Lava, StyleId::Space,
    StyleId::Classic, StyleId::Cave, StyleId::Chaos,    StyleId::Beach};

struct LayerToggles {
    bool background = true;
    bool particles = true;
    bool effects = true;
    bool decoration = true;
    bool any() const { return background || particles || effects || decoration; }
};

struct Options {
    StyleId style = StyleId::Neon;
    LayerToggles layers;
    float density = 1.f;
    std::uint32_t seed = 1337;
};

struct Bounds {
    float minX = 0, maxX = 0, minY = 0, maxY = 0;
    float width() const { return maxX - minX; }
    float height() const { return maxY - minY; }
};

struct Rgb {
    std::uint8_t r = 0, g = 0, b = 0;
};

// Nombre tal como aparece en mod.json ("one-of") y en el popup.
std::string_view styleSettingName(StyleId s);
StyleId styleFromSettingName(std::string_view n);

// Implementados en Settings.cpp (usan la API de Geode).
Options loadDefaults();
void saveDefaults(Options const& o);

}  // namespace autodeco
