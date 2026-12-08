#include <algorithm>

#include "Layers.hpp"

namespace autodeco {

using namespace native;

static ObjectWriter colorTrigger(float x, float y, int channel, Rgb c, float opacity, bool blending) {
    ObjectWriter o(kColorTrigger, x, y);
    o.i(key::kTrigR, c.r).i(key::kTrigG, c.g).i(key::kTrigB, c.b).f(key::kDuration, 0.f);
    o.i(key::kTargetColor, channel).f(key::kOpacity, opacity);
    if (blending) o.i(key::kBlending, 1);
    return o;
}

// Colores de fondo/suelo/línea + los 4 canales de deco (se aplican al inicio del rango).
void generatePalette(StyleDef const& st, Bounds const& b, Sink& out) {
    float x = std::max(b.minX, 15.f);
    int lane = 0;
    out.addTrigger(colorTrigger(x, triggerY(b, lane++), kChBackground, st.background, 1.f, false));
    out.addTrigger(colorTrigger(x, triggerY(b, lane++), kChGround, st.ground, 1.f, false));
    out.addTrigger(colorTrigger(x, triggerY(b, lane++), kChGround2, st.ground, 1.f, false));
    out.addTrigger(colorTrigger(x, triggerY(b, lane++), kChLine, st.line, 1.f, false));
    for (int i = 0; i < kDecoChannelCount; ++i) {
        auto const& c = st.channels[static_cast<std::size_t>(i)];
        out.addTrigger(colorTrigger(x, triggerY(b, lane++), kDecoChannelBase + i, c.color, c.opacity, c.blending));
    }
}

void generateBackground(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out) {
    // Suelo: "Hide Ground" del Options trigger (solo visual; la colisión del suelo sigue existiendo).
    if (st.hideGround) {
        ObjectWriter o(kOptionsTrigger, std::max(b.minX, 15.f), triggerY(b, 9));
        o.i(key::kHideGround, 1);
        out.addTrigger(o);
    }
    for (auto const& spec : st.background_layers) placePattern(spec, b, rng, density, out);
}

}  // namespace autodeco
