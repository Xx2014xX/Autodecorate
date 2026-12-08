#pragma once
#include <Geode/Geode.hpp>

#include "Sink.hpp"

namespace autodeco {

// Reserva (y recuerda por nivel) 3 grupos libres: marker, motionA, motionB.
Groups resolveGroups(LevelEditorLayer* lel);
bool hasGroup(GameObject* obj, int group);
// Borra TODO lo que lleve el grupo marker. Devuelve cuántos objetos eliminó.
std::size_t clearDecorations(LevelEditorLayer* lel, Groups const& g);

}  // namespace autodeco
