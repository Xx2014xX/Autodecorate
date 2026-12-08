#include <algorithm>
#include <cmath>

#include "Layers.hpp"

namespace autodeco {

float triggerY(Bounds const& b, int lane) { return b.maxY + 60.f + 30.f * static_cast<float>(lane); }

static float snap30(float v) { return std::max(30.f, std::round(v / 30.f) * 30.f); }

void placePattern(PatternSpec const& s, Bounds const& b, Rng& rng, float density, Sink& out) {
    float dens = std::clamp(density, 0.25f, 2.5f);
    float step = std::max(8.f, s.spacing / dens);
    auto pickW = [&] { float w = rng.range(s.minW, s.maxW); return s.snapToGrid ? snap30(w) : w; };
    auto pickH = [&] { float h = rng.range(s.minH, s.maxH); return s.snapToGrid ? snap30(h) : h; };

    BlockDesc d;
    d.channel = s.channel;
    d.zLayer = s.zLayer;
    d.zOrder = s.zOrder;
    d.motion = s.motion;

    switch (s.pattern) {
        case Pattern::Columns:
            for (float x = b.minX; x <= b.maxX && !out.full(); x += step * rng.range(0.7f, 1.3f)) {
                d.w = pickW();
                d.h = pickH();
                d.x = x;
                d.y = b.minY + d.h / 2.f;  // anclado al suelo
                out.addBlock(d);
            }
            break;
        case Pattern::Hanging:
            for (float x = b.minX; x <= b.maxX && !out.full(); x += step * rng.range(0.7f, 1.3f)) {
                d.w = pickW();
                d.h = pickH();
                d.x = x;
                d.y = b.maxY - d.h / 2.f;  // colgando del techo
                out.addBlock(d);
            }
            break;
        case Pattern::Dots:
        case Pattern::Diamonds:
            for (float x = b.minX; x <= b.maxX && !out.full(); x += step * rng.range(0.6f, 1.4f)) {
                d.w = pickW();
                d.h = pickH();
                d.x = x;
                float t = rng.range(s.yMin, s.yMax);
                d.y = b.minY + t * b.height();
                d.rot = s.pattern == Pattern::Diamonds ? 45.f : (s.randomRot ? rng.range(0.f, 360.f) : 0.f);
                if (s.randomRot && s.pattern == Pattern::Diamonds) d.rot = rng.range(0.f, 360.f);
                out.addBlock(d);
            }
            break;
        case Pattern::Bands: {
            float w = std::max(s.maxW, 30.f);
            for (float x = b.minX; x <= b.maxX && !out.full(); x += w * 0.98f) {
                d.w = w;
                d.h = pickH();
                d.x = x;
                float t = (s.yMin + s.yMax) * 0.5f;
                d.y = b.minY + t * b.height() + d.h / 2.f;
                out.addBlock(d);
            }
            break;
        }
    }
}

}  // namespace autodeco
