#pragma once
// ============================================================================
//  TODOS los IDs/keys "crudos" del juego viven AQUÍ y solo aquí.
//  Si algo no se comporta como esperas, este es el único archivo que tocas.
//
//  [OK]     = confiable (formato de guardado estable desde 2.1/2.2)
//  [VERIFY] = verifica en tu GD 2.2091 con el botón "Log" del popup:
//             coloca a mano el trigger/objeto, selecciónalo, pulsa "Log" y
//             compara las keys que salen en el log de Geode con estas.
// ============================================================================
namespace autodeco::native {

// --- Objetos ---------------------------------------------------------------
inline constexpr int kBlock = 1;             // [OK] bloque básico (se hace atravesable)
inline constexpr int kParticleObject = 2065; // [OK] objeto "Particle"

// --- Triggers --------------------------------------------------------------
inline constexpr int kColorTrigger = 899;    // [OK]
inline constexpr int kMoveTrigger = 901;     // [OK]
inline constexpr int kPulseTrigger = 1006;   // [OK]
inline constexpr int kAlphaTrigger = 1007;   // [OK]
inline constexpr int kShakeTrigger = 1520;   // [OK]
inline constexpr int kZoomTrigger = 1913;    // [OK]
inline constexpr int kOptionsTrigger = 2899; // [OK]

// --- Canales de color ------------------------------------------------------
inline constexpr int kChBackground = 1000;   // [OK] BG
inline constexpr int kChGround = 1001;       // [OK] G1
inline constexpr int kChLine = 1002;         // [OK] línea
inline constexpr int kChGround2 = 1009;      // [OK] G2
// Canales custom reservados para la decoración (kBase .. kBase+3).
// Cámbialos si tu nivel ya usa 980-983.
inline constexpr int kDecoChannelBase = 980;
inline constexpr int kDecoChannelCount = 4;

// --- Keys del string de objeto --------------------------------------------
namespace key {
inline constexpr int kX = 2;                 // [OK]
inline constexpr int kY = 3;                 // [OK]
inline constexpr int kFlipX = 4;             // [OK]
inline constexpr int kFlipY = 5;             // [OK]
inline constexpr int kRotation = 6;          // [OK]
inline constexpr int kTrigR = 7;             // [OK]
inline constexpr int kTrigG = 8;             // [OK]
inline constexpr int kTrigB = 9;             // [OK]
inline constexpr int kDuration = 10;         // [OK]
inline constexpr int kBlending = 17;         // [OK]
inline constexpr int kColor1 = 21;           // [OK] canal de color principal
inline constexpr int kTargetColor = 23;      // [OK] canal objetivo del color trigger
inline constexpr int kZLayer = 24;           // [OK]
inline constexpr int kZOrder = 25;           // [OK]
inline constexpr int kMoveX = 28;            // [OK]
inline constexpr int kMoveY = 29;            // [OK]
inline constexpr int kEasing = 30;           // [OK]
inline constexpr int kOpacity = 35;          // [OK] (color/alpha trigger)
inline constexpr int kPulseFadeIn = 45;      // [OK]
inline constexpr int kPulseHold = 46;        // [OK]
inline constexpr int kPulseFadeOut = 47;     // [OK]
inline constexpr int kPulseMode = 48;        // [VERIFY] 0 = RGB
inline constexpr int kTargetGroup = 51;      // [OK] grupo objetivo / canal objetivo en pulse
inline constexpr int kPulseTargetType = 52;  // [VERIFY] 0 = canal de color, 1 = grupo
inline constexpr int kGroups = 57;           // [OK] "1.2.3"
inline constexpr int kShakeStrength = 75;    // [VERIFY]
inline constexpr int kShakeInterval = 84;    // [VERIFY]
inline constexpr int kEasingRate = 85;       // [OK]
inline constexpr int kNoTouch = 121;         // [VERIFY] "No touch" (se re-verifica en código con m_isNoTouch)
inline constexpr int kScaleX = 128;          // [OK]
inline constexpr int kScaleY = 129;          // [OK]
inline constexpr int kParticleData = 145;    // [OK] string de partícula (preset)
inline constexpr int kZoom = 371;            // [VERIFY]
inline constexpr int kHideGround = 509;      // [VERIFY] Options trigger -> Hide Ground
}  // namespace key

// Z layers: SOLO valores negativos (siempre por detrás del jugador).
inline constexpr int kZBackground = -3;      // B4
inline constexpr int kZDecoration = -1;      // B3

inline constexpr float kBlockSize = 30.f;
inline constexpr float kUnitsPerSecond = 311.58f;  // velocidad 1x

}  // namespace autodeco::native
