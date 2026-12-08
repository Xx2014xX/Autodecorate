#include "Decorator.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Groups.hpp"
#include "NativeIds.hpp"
#include "Rng.hpp"
#include "Sink.hpp"
#include "layers/Layers.hpp"
#include "styles/StyleDef.hpp"

using namespace geode::prelude;

namespace autodeco {

namespace {

constexpr std::size_t kHardObjectLimit = 60000;  // margen bajo el límite del juego

// Rango a decorar: selección actual o, si no hay, todo el nivel. Ignora lo auto-decorado.
Bounds computeBounds(EditorUI* ui, LevelEditorLayer* lel, Groups const& g, bool& fromSelection) {
    auto scan = [&](CCArray* arr, float& x0, float& x1, float& y0, float& y1) {
        bool any = false;
        if (!arr) return any;
        for (auto* obj : CCArrayExt<GameObject*>(arr)) {
            if (!obj || hasGroup(obj, g.marker)) continue;
            auto p = obj->getPosition();
            if (!std::isfinite(p.x) || !std::isfinite(p.y)) continue;
            x0 = std::min(x0, p.x); x1 = std::max(x1, p.x);
            y0 = std::min(y0, p.y); y1 = std::max(y1, p.y);
            any = true;
        }
        return any;
    };

    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    Bounds b;
    if (scan(ui->getSelectedObjects(), x0, x1, y0, y1)) {
        fromSelection = true;
        b.minX = std::max(0.f, x0 - 15.f); b.maxX = x1 + 15.f;
        b.minY = std::max(0.f, y0 - 30.f); b.maxY = y1 + 60.f;
        if (b.height() < 240.f) b.maxY = b.minY + 240.f;
        return b;
    }
    fromSelection = false;
    x0 = 1e9f; x1 = -1e9f; y0 = 1e9f; y1 = -1e9f;
    bool any = scan(lel->m_objects, x0, x1, y0, y1);
    b.minX = 0.f;
    b.maxX = any ? x1 + 300.f : 3000.f;
    b.minY = 0.f;
    b.maxY = any ? std::max(300.f, y1 + 90.f) : 450.f;
    return b;
}

}  // namespace

Result applyStyle(EditorUI* ui, Options const& opt) {
    if (!ui || !ui->m_editorLayer) return {false, "Editor no disponible."};
    if (!opt.layers.any()) return {false, "Activa al menos una capa."};
    auto* lel = ui->m_editorLayer;

    Groups g = resolveGroups(lel);
    if (!g.valid()) return {false, "No se pudieron reservar grupos libres."};

    // 1) Bounds ANTES de borrar (la selección podría contener objetos auto-decorados).
    bool fromSel = false;
    Bounds b = computeBounds(ui, lel, g, fromSel);
    if (b.width() < 60.f) return {false, "El rango a decorar es demasiado pequeño."};

    // 2) Limpiar lo anterior: sin duplicados al reaplicar.
    ui->deselectAll();
    auto removed = clearDecorations(lel, g);

    // 3) Generar (los triggers primero para que el tope de objetos nunca los deje fuera).
    auto const& st = getStyle(opt.style);
    std::size_t existing = lel->m_objects ? lel->m_objects->count() : 0;
    std::size_t userCap = static_cast<std::size_t>(Mod::get()->getSettingValue<int64_t>("max-objects"));
    std::size_t room = kHardObjectLimit > existing ? kHardObjectLimit - existing : 0;
    Sink sink(g, std::min(userCap, room));
    Rng rng(opt.seed ^ (static_cast<std::uint32_t>(opt.style) * 2654435761u));
    float dens = std::clamp(opt.density, 0.25f, 2.0f);

    if (opt.layers.background || opt.layers.decoration) generatePalette(st, b, sink);
    if (opt.layers.effects) generateEffects(st, b, rng, dens, sink);
    if (opt.layers.background) generateBackground(st, b, rng, dens, sink);
    if (opt.layers.decoration) generateDecoration(st, b, rng, dens, sink);
    if (opt.layers.particles) generateParticles(st, b, rng, dens, sink);

    if (sink.count() == 0) return {false, "No se generó nada (¿tope de objetos alcanzado?)."};

    // 4) Crear bloques/triggers desde el formato de guardado nativo.
    auto str = sink.objectString();
    if (!str.empty()) {
        // TODO: confirmar firma/significado de los bools de createObjectsFromString en v6
        //       (BetterEdit la usa como (str, true, true)).
        CCArray* made = lel->createObjectsFromString(str, true, true);
        if (!made) return {false, "El juego rechazó los datos generados; no se añadió nada."};

        // Fail-closed: todo bloque creado DEBE ser atravesable, o se elimina.
        std::vector<GameObject*> bad;
        for (auto* obj : CCArrayExt<GameObject*>(made)) {
            if (obj && obj->m_objectID == native::kBlock) {
                obj->m_isNoTouch = true;  // TODO: confirmar el nombre del campo en los bindings v6
                if (!obj->m_isNoTouch) bad.push_back(obj);
            }
        }
        for (auto* obj : bad) lel->removeObject(obj, true);
    }

    // 5) Partículas por defecto: se crean con el createObject del editor (datos válidos del juego).
    for (auto const& p : sink.particles()) {
        // TODO: confirmar el 3er parámetro de createObject (aquí: sin undo).
        auto* o = lel->createObject(native::kParticleObject, ccp(p.x, p.y), true);
        if (o) o->addToGroup(g.marker);
    }

    log::info("Auto Decorate [{}]: {} bloques, {} triggers, {} partículas, {} rechazados, {} previos eliminados",
              st.label, sink.blockCount(), sink.triggerCount(), sink.particles().size(), sink.rejected(), removed);

    return {true, std::format("{}: {} bloques, {} triggers, {} partículas ({}).", st.label, sink.blockCount(),
                              sink.triggerCount(), sink.particles().size(),
                              fromSel ? "selección" : "todo el nivel")};
}

Result clearStyle(EditorUI* ui) {
    if (!ui || !ui->m_editorLayer) return {false, "Editor no disponible."};
    auto* lel = ui->m_editorLayer;
    Groups g = resolveGroups(lel);
    ui->deselectAll();
    auto n = clearDecorations(lel, g);
    return {true, std::format("Eliminados {} objetos auto-decorados.", n)};
}

Result dumpSelected(EditorUI* ui) {
    if (!ui || !ui->m_editorLayer) return {false, "Editor no disponible."};
    auto* sel = ui->getSelectedObjects();
    if (!sel || sel->count() == 0) return {false, "Selecciona primero un objeto o trigger."};
    for (auto* obj : CCArrayExt<GameObject*>(sel)) {
        // TODO: confirmar la firma de getSaveString en v6.
        log::info("[Auto Decorate dump] {}", std::string(obj->getSaveString(ui->m_editorLayer)));
    }
    return {true, "String(s) volcado(s) al log de Geode."};
}

}  // namespace autodeco
