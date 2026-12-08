#pragma once
#include <array>
#include <vector>

#include "core/Types.hpp"

namespace autodeco {

enum class Pattern { Columns, Hanging, Dots, Bands, Diamonds };

struct ChannelDef {
    Rgb color;
    float opacity = 1.f;
    bool blending = false;
};

struct PatternSpec {
    Pattern pattern;
    float spacing;
    float minW, maxW, minH, maxH;
    int channel;
    int zLayer = -3;
    int zOrder = -10;
    int motion = 0;          // 0 ninguno, 1 motionA, 2 motionB
    float yMin = 0.f;        // fracciones de la altura (Dots/Bands/Diamonds)
    float yMax = 1.f;
    bool snapToGrid = false; // tamaños múltiplos de 30 (estilo píxel)
    bool randomRot = false;
};

struct EffectSpec {
    // Pulso de color sobre un canal de deco
    float pulseEvery = 0.f;  // unidades entre pulsos (0 = desactivado)
    int pulseChannel = 2;
    Rgb pulseColor{255, 255, 255};
    bool pulseRandomColor = false;
    // Flotación (Move) de los grupos motionA/motionB
    float floatAmp = 0.f;    // unidades
    float floatSeconds = 2.5f;
    // Parpadeo (Alpha) del grupo motionB
    float flickerEvery = 0.f;
    float flickerLow = 0.3f;
    // Golpe de zoom
    float zoomPunch = 0.f;   // p. ej. 0.04
    float zoomEvery = 0.f;
    // Shake
    float shakeStrength = 0.f;
    float shakeEvery = 0.f;
};

struct ParticleSpec {
    float spacing = 500.f;
    // String de partícula nativo (key 145) copiado de un objeto real. Vacío = preset por defecto del juego.
    const char* preset = "";
};

struct StyleDef {
    StyleId id;
    const char* label;
    Rgb background, ground, line;
    std::array<ChannelDef, 4> channels;
    bool hideGround;
    std::vector<PatternSpec> background_layers;
    std::vector<PatternSpec> decoration_layers;
    ParticleSpec particles;
    EffectSpec fx;
};

StyleDef const& getStyle(StyleId id);

}  // namespace autodeco
