#pragma once
#include "core/Rng.hpp"
#include "core/Sink.hpp"
#include "styles/StyleDef.hpp"

namespace autodeco {

// Cada capa es una función independiente: para añadir una capa nueva, crea su
// .cpp, declárala aquí y llámala desde Decorator::applyStyle.
void generatePalette(StyleDef const& st, Bounds const& b, Sink& out);      // colores BG/suelo/deco
void generateBackground(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out);
void generateDecoration(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out);
void generateEffects(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out);
void generateParticles(StyleDef const& st, Bounds const& b, Rng& rng, float density, Sink& out);

// Utilidad compartida
void placePattern(PatternSpec const& spec, Bounds const& b, Rng& rng, float density, Sink& out);
float triggerY(Bounds const& b, int lane);

}  // namespace autodeco
