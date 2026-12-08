#include <algorithm>

#include "Layers.hpp"

namespace autodeco {

static constexpr std::size_t kMaxParticleObjects = 150;  // las partículas pesan en FPS

void generateParticles(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out) {
    float step = std::max(60.f, st.particles.spacing / std::clamp(density, 0.25f, 2.5f));
    std::size_t n = 0;
    for (float x = b.minX + step * 0.5f; x <= b.maxX && n < kMaxParticleObjects && !out.full();
         x += step * rng.range(0.8f, 1.2f), ++n) {
        float y = b.minY + rng.range(0.1f, 0.9f) * b.height();
        out.addParticle(x, y, st.particles.preset);
    }
}

}  // namespace autodeco
