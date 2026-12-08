#include "Layers.hpp"

namespace autodeco {

void generateDecoration(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out) {
    for (auto const& spec : st.decoration_layers) placePattern(spec, b, rng, density, out);
}

}  // namespace autodeco
