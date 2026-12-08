#pragma once
#include <string>

#include <Geode/Geode.hpp>

#include "Types.hpp"

namespace autodeco {

struct Result {
    bool ok = false;
    std::string message;
};

// Limpia lo auto-decorado anterior y aplica el estilo (idempotente: reaplicar no duplica).
Result applyStyle(EditorUI* ui, Options const& opt);
// Elimina solo lo creado por el mod.
Result clearStyle(EditorUI* ui);
// Herramienta de verificación: vuelca al log el string guardado de los objetos seleccionados.
Result dumpSelected(EditorUI* ui);

}  // namespace autodeco
