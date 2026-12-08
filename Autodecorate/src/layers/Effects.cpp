#include <algorithm>

#include "Layers.hpp"

namespace autodeco {

using namespace native;

static ObjectWriter pulse(float x, float y, int channel, Rgb c, float fadeIn, float hold, float fadeOut) {
    ObjectWriter o(kPulseTrigger, x, y);
    o.i(key::kTrigR, c.r).i(key::kTrigG, c.g).i(key::kTrigB, c.b);
    o.f(key::kPulseFadeIn, fadeIn).f(key::kPulseHold, hold).f(key::kPulseFadeOut, fadeOut);
    o.i(key::kPulseMode, 0).i(key::kPulseTargetType, 0).i(key::kTargetGroup, channel);
    return o;
}

static ObjectWriter move(float x, float y, int group, float dy, float seconds) {
    ObjectWriter o(kMoveTrigger, x, y);
    o.f(key::kMoveX, 0.f).f(key::kMoveY, dy).f(key::kDuration, seconds);
    o.i(key::kTargetGroup, group).i(key::kEasing, 1).f(key::kEasingRate, 2.f);
    return o;
}

static ObjectWriter alpha(float x, float y, int group, float opacity, float seconds) {
    ObjectWriter o(kAlphaTrigger, x, y);
    o.f(key::kOpacity, opacity).f(key::kDuration, seconds).i(key::kTargetGroup, group);
    return o;
}

void generateEffects(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out) {
    auto const& fx = st.fx;
    float dens = std::clamp(density, 0.25f, 2.5f);
    float x0 = std::max(b.minX, 15.f) + 60.f;  // después de los triggers de paleta
    float x1 = b.maxX;
    auto const& g = out.groups();

    // 1) Pulsos de color sobre un canal de deco
    if (fx.pulseEvery > 0.f) {
        float step = std::max(60.f, fx.pulseEvery / dens);
        int ch = kDecoChannelBase + std::clamp(fx.pulseChannel, 0, kDecoChannelCount - 1);
        for (float x = x0; x < x1 && !out.full(); x += step * rng.range(0.85f, 1.15f)) {
            Rgb c = fx.pulseColor;
            if (fx.pulseRandomColor)
                c = {static_cast<std::uint8_t>(rng.irange(60, 255)), static_cast<std::uint8_t>(rng.irange(60, 255)),
                     static_cast<std::uint8_t>(rng.irange(60, 255))};
            out.addTrigger(pulse(x, triggerY(b, 10), ch, c, 0.05f, 0.05f, 0.25f));
        }
    }

    // 2) Flotación: motionA sube cuando motionB baja y viceversa
    if (fx.floatAmp > 0.f) {
        float step = fx.floatSeconds * kUnitsPerSecond;
        bool up = true;
        for (float x = x0; x < x1 && !out.full(); x += step, up = !up) {
            float dy = up ? fx.floatAmp : -fx.floatAmp;
            out.addTrigger(move(x, triggerY(b, 11), g.motionA, dy, fx.floatSeconds));
            out.addTrigger(move(x, triggerY(b, 12), g.motionB, -dy, fx.floatSeconds));
        }
    }

    // 3) Parpadeo del grupo motionB
    if (fx.flickerEvery > 0.f) {
        float step = std::max(80.f, fx.flickerEvery / dens);
        bool low = true;
        for (float x = x0; x < x1 && !out.full(); x += step * rng.range(0.8f, 1.2f), low = !low)
            out.addTrigger(alpha(x, triggerY(b, 13), g.motionB, low ? fx.flickerLow : 1.f, 0.25f));
    }

    // 4) Golpes de zoom (siempre vuelven a 1.0)
    if (fx.zoomPunch > 0.f && fx.zoomEvery > 0.f) {
        float step = std::max(200.f, fx.zoomEvery / dens);
        for (float x = x0; x < x1 && !out.full(); x += step) {
            ObjectWriter in(kZoomTrigger, x, triggerY(b, 14));
            in.f(key::kZoom, 1.f + fx.zoomPunch).f(key::kDuration, 0.1f);
            ObjectWriter back(kZoomTrigger, x + 0.15f * kUnitsPerSecond, triggerY(b, 14));
            back.f(key::kZoom, 1.f).f(key::kDuration, 0.3f);
            out.addTrigger(in);
            out.addTrigger(back);
        }
    }

    // 5) Shake suave
    if (fx.shakeStrength > 0.f && fx.shakeEvery > 0.f) {
        float step = std::max(300.f, fx.shakeEvery / dens);
        for (float x = x0; x < x1 && !out.full(); x += step) {
            ObjectWriter o(kShakeTrigger, x, triggerY(b, 15));
            o.f(key::kShakeStrength, fx.shakeStrength).f(key::kShakeInterval, 0.05f).f(key::kDuration, 0.4f);
            out.addTrigger(o);
        }
    }
}

}  // namespace autodeco
