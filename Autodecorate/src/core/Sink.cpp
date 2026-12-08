#include "Sink.hpp"

#include <algorithm>
#include <cmath>

namespace autodeco {

bool isSafePosition(float x, float y) {
    return std::isfinite(x) && std::isfinite(y) && x >= -100.f && x <= 400000.f && y >= -300.f &&
           y <= 30000.f;
}

bool Sink::addBlock(BlockDesc const& d) {
    if (full()) return false;
    if (!isSafePosition(d.x, d.y) || !std::isfinite(d.w) || !std::isfinite(d.h) ||
        !std::isfinite(d.rot)) {
        ++m_rejected;
        return false;
    }
    using namespace native;
    float w = std::clamp(d.w, 3.f, 900.f);
    float h = std::clamp(d.h, 3.f, 900.f);
    int ch = kDecoChannelBase + std::clamp(d.channel, 0, kDecoChannelCount - 1);
    int motion = d.motion == 1 ? m_g.motionA : d.motion == 2 ? m_g.motionB : 0;

    ObjectWriter o(kBlock, d.x, d.y);
    o.f(key::kScaleX, w / kBlockSize).f(key::kScaleY, h / kBlockSize);
    if (d.rot != 0.f) o.f(key::kRotation, d.rot);
    o.i(key::kColor1, ch)
        .i(key::kZLayer, std::min(d.zLayer, -1))  // nunca por delante del jugador
        .i(key::kZOrder, d.zOrder)
        .i(key::kNoTouch, 1)                      // atravesable (se re-verifica al crear)
        .groups({m_g.marker, motion});
    m_objs.push_back(o.str());
    ++m_blocks;
    return true;
}

bool Sink::addTrigger(ObjectWriter w) {
    if (full()) return false;
    w.groups({m_g.marker});
    m_objs.push_back(w.str());
    ++m_triggers;
    return true;
}

bool Sink::addParticle(float x, float y, std::string const& preset) {
    if (full()) return false;
    if (!isSafePosition(x, y)) {
        ++m_rejected;
        return false;
    }
    if (preset.empty()) {
        // Sin preset: Decorator lo crea con el createObject del editor (datos por defecto del juego).
        m_particles.push_back({x, y});
    } else {
        ObjectWriter o(native::kParticleObject, x, y);
        o.s(native::key::kParticleData, preset).groups({m_g.marker});
        m_objs.push_back(o.str());
    }
    return true;
}

std::string Sink::objectString() const {
    std::string out;
    for (auto const& s : m_objs) out += s;
    return out;
}

}  // namespace autodeco
