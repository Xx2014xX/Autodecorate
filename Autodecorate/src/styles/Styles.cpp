#include "StyleDef.hpp"

namespace autodeco {

namespace {

using P = Pattern;

std::vector<StyleDef> buildStyles() {
    std::vector<StyleDef> v;

    // ---- Void ---------------------------------------------------------------
    v.push_back({
        StyleId::Void, "Void",
        {0, 0, 0}, {8, 8, 12}, {90, 90, 120},
        {{{{18, 18, 28}, 0.6f, false}, {{40, 40, 60}, 0.5f, false},
          {{150, 150, 200}, 0.7f, false}, {{255, 255, 255}, 0.35f, true}}},
        true,
        {{P::Columns, 260.f, 10.f, 24.f, 150.f, 420.f, 0},
         {P::Dots, 200.f, 3.f, 6.f, 3.f, 6.f, 2, -3, -9, 0, 0.1f, 0.95f}},
        {{P::Dots, 320.f, 4.f, 9.f, 4.f, 9.f, 3, -1, -5, 1, 0.1f, 0.9f}},
        {700.f, ""},
        {.pulseEvery = 900.f, .pulseChannel = 2, .pulseColor = {200, 200, 255},
         .floatAmp = 8.f, .floatSeconds = 2.5f}
    });

    // ---- Neon ---------------------------------------------------------------
    v.push_back({
        StyleId::Neon, "Neon",
        {8, 0, 24}, {20, 0, 40}, {255, 0, 200},
        {{{{60, 0, 120}, 0.5f, false}, {{0, 255, 255}, 0.35f, false},
          {{255, 0, 200}, 0.8f, false}, {{0, 255, 160}, 0.5f, true}}},
        false,
        {{P::Columns, 90.f, 24.f, 40.f, 120.f, 360.f, 0},
         {P::Diamonds, 260.f, 30.f, 60.f, 30.f, 60.f, 1, -3, -9, 0, 0.2f, 0.9f}},
        {{P::Columns, 240.f, 3.f, 5.f, 60.f, 200.f, 2, -1, -4, 1},
         {P::Dots, 180.f, 5.f, 9.f, 5.f, 9.f, 3, -1, -3, 2, 0.1f, 0.95f}},
        {360.f, ""},
        {.pulseEvery = 300.f, .pulseChannel = 2, .pulseColor = {255, 60, 220},
         .floatAmp = 6.f, .floatSeconds = 2.f,
         .flickerEvery = 420.f, .flickerLow = 0.35f,
         .zoomPunch = 0.03f, .zoomEvery = 600.f}
    });

    // ---- 8-Bit --------------------------------------------------------------
    v.push_back({
        StyleId::EightBit, "8-Bit",
        {18, 24, 60}, {40, 120, 40}, {255, 255, 255},
        {{{{30, 40, 110}, 0.8f, false}, {{60, 80, 170}, 0.7f, false},
          {{255, 220, 40}, 0.9f, false}, {{240, 70, 70}, 0.9f, false}}},
        false,
        {{P::Columns, 90.f, 30.f, 60.f, 60.f, 210.f, 0, -3, -10, 0, 0.f, 1.f, true},
         {P::Columns, 150.f, 30.f, 30.f, 30.f, 120.f, 1, -3, -9, 0, 0.f, 1.f, true}},
        {{P::Dots, 160.f, 6.f, 9.f, 6.f, 9.f, 2, -1, -4, 0, 0.3f, 1.f},
         {P::Dots, 420.f, 30.f, 30.f, 30.f, 30.f, 3, -1, -3, 0, 0.0f, 0.2f, true}},
        {480.f, ""},
        {.pulseEvery = 480.f, .pulseChannel = 2, .pulseColor = {255, 255, 120}}
    });

    // ---- Lava ---------------------------------------------------------------
    v.push_back({
        StyleId::Lava, "Lava",
        {30, 5, 0}, {120, 20, 0}, {255, 140, 0},
        {{{{70, 10, 0}, 0.7f, false}, {{140, 30, 0}, 0.6f, false},
          {{255, 120, 0}, 0.9f, false}, {{255, 220, 60}, 0.6f, true}}},
        false,
        {{P::Hanging, 80.f, 24.f, 60.f, 60.f, 220.f, 0},
         {P::Columns, 110.f, 40.f, 90.f, 30.f, 140.f, 1, -3, -9}},
        {{P::Bands, 120.f, 120.f, 120.f, 18.f, 36.f, 2, -1, -4, 1, 0.f, 0.05f},
         {P::Dots, 130.f, 4.f, 8.f, 4.f, 8.f, 3, -1, -3, 2, 0.f, 0.7f}},
        {300.f, ""},
        {.pulseEvery = 450.f, .pulseChannel = 2, .pulseColor = {255, 170, 40},
         .floatAmp = 10.f, .floatSeconds = 2.f,
         .shakeStrength = 1.5f, .shakeEvery = 1500.f}
    });

    // ---- Space --------------------------------------------------------------
    v.push_back({
        StyleId::Space, "Space",
        {0, 0, 12}, {5, 5, 20}, {120, 160, 255},
        {{{{10, 10, 40}, 0.8f, false}, {{40, 30, 100}, 0.5f, false},
          {{255, 255, 255}, 0.9f, false}, {{120, 180, 255}, 0.5f, true}}},
        true,
        {{P::Dots, 60.f, 2.f, 5.f, 2.f, 5.f, 2, -3, -10, 0, 0.f, 1.f},
         {P::Dots, 700.f, 90.f, 200.f, 90.f, 200.f, 1, -3, -11, 0, 0.2f, 0.9f}},
        {{P::Dots, 320.f, 4.f, 10.f, 4.f, 10.f, 3, -1, -4, 1, 0.05f, 0.95f}},
        {420.f, ""},
        {.pulseEvery = 1000.f, .pulseChannel = 3, .pulseColor = {160, 200, 255},
         .floatAmp = 12.f, .floatSeconds = 3.f,
         .zoomPunch = 0.02f, .zoomEvery = 1200.f}
    });

    // ---- 1.0 (clásico) ------------------------------------------------------
    v.push_back({
        StyleId::Classic, "1.0",
        {0, 102, 255}, {0, 60, 150}, {255, 255, 255},
        {{{{0, 80, 200}, 0.7f, false}, {{0, 60, 160}, 0.6f, false},
          {{255, 255, 255}, 0.35f, false}, {{255, 255, 255}, 0.2f, true}}},
        false,
        {{P::Columns, 120.f, 60.f, 90.f, 90.f, 240.f, 0, -3, -10},
         {P::Columns, 200.f, 30.f, 30.f, 30.f, 120.f, 1, -3, -9, 0, 0.f, 1.f, true}},
        {{P::Columns, 300.f, 30.f, 30.f, 30.f, 60.f, 2, -1, -4, 0, 0.f, 1.f, true}},
        {600.f, ""},
        {.pulseEvery = 400.f, .pulseChannel = 2, .pulseColor = {255, 255, 255}}
    });

    // ---- Cueva --------------------------------------------------------------
    v.push_back({
        StyleId::Cave, "Cueva",
        {20, 12, 8}, {45, 30, 20}, {120, 90, 60},
        {{{{40, 28, 20}, 0.8f, false}, {{70, 50, 35}, 0.7f, false},
          {{110, 85, 60}, 0.8f, false}, {{255, 200, 120}, 0.25f, true}}},
        false,
        {{P::Hanging, 70.f, 24.f, 60.f, 60.f, 200.f, 0},
         {P::Columns, 100.f, 24.f, 54.f, 30.f, 120.f, 1, -3, -9}},
        {{P::Dots, 240.f, 4.f, 8.f, 4.f, 8.f, 3, -1, -3, 2, 0.1f, 0.9f}},
        {520.f, ""},
        {.pulseEvery = 900.f, .pulseChannel = 3, .pulseColor = {255, 200, 120},
         .floatAmp = 5.f, .floatSeconds = 3.f,
         .flickerEvery = 360.f, .flickerLow = 0.25f}
    });

    // ---- Caos ---------------------------------------------------------------
    v.push_back({
        StyleId::Chaos, "Caos",
        {25, 0, 25}, {60, 0, 60}, {255, 230, 0},
        {{{{255, 0, 80}, 0.5f, false}, {{0, 200, 255}, 0.5f, false},
          {{255, 230, 0}, 0.8f, false}, {{160, 0, 255}, 0.6f, true}}},
        false,
        {{P::Diamonds, 140.f, 40.f, 110.f, 40.f, 110.f, 0, -3, -10, 0, 0.f, 1.f, false, true},
         {P::Dots, 100.f, 10.f, 70.f, 10.f, 70.f, 1, -3, -9, 0, 0.f, 1.f, false, true}},
        {{P::Diamonds, 180.f, 8.f, 20.f, 8.f, 20.f, 2, -1, -4, 1, 0.f, 1.f, false, true},
         {P::Dots, 150.f, 5.f, 12.f, 5.f, 12.f, 3, -1, -3, 2, 0.f, 1.f}},
        {220.f, ""},
        {.pulseEvery = 120.f, .pulseChannel = 2, .pulseRandomColor = true,
         .floatAmp = 14.f, .floatSeconds = 1.5f,
         .flickerEvery = 200.f, .flickerLow = 0.2f,
         .zoomPunch = 0.05f, .zoomEvery = 360.f,
         .shakeStrength = 2.5f, .shakeEvery = 480.f}
    });

    // ---- Beach --------------------------------------------------------------
    v.push_back({
        StyleId::Beach, "Beach",
        {120, 210, 255}, {240, 210, 140}, {255, 255, 255},
        {{{{255, 240, 170}, 0.9f, false}, {{30, 150, 220}, 0.8f, false},
          {{255, 255, 255}, 0.7f, false}, {{255, 180, 60}, 0.4f, true}}},
        false,
        {{P::Bands, 120.f, 120.f, 120.f, 40.f, 60.f, 1, -3, -10, 1, 0.f, 0.04f},
         {P::Dots, 280.f, 60.f, 120.f, 24.f, 40.f, 2, -3, -9, 0, 0.75f, 0.95f}},
        {{P::Columns, 400.f, 6.f, 8.f, 70.f, 120.f, 0, -1, -4},
         {P::Dots, 500.f, 24.f, 40.f, 12.f, 20.f, 3, -1, -3, 2, 0.f, 0.15f}},
        {650.f, ""},
        {.pulseEvery = 800.f, .pulseChannel = 3, .pulseColor = {255, 200, 100},
         .floatAmp = 6.f, .floatSeconds = 2.5f}
    });

    return v;
}

}  // namespace

StyleDef const& getStyle(StyleId id) {
    static std::vector<StyleDef> const styles = buildStyles();
    for (auto const& s : styles)
        if (s.id == id) return s;
    return styles.front();
}

}  // namespace autodeco
