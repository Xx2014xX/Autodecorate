#include "Groups.hpp"

#include <set>
#include <vector>

using namespace geode::prelude;

namespace autodeco {

bool hasGroup(GameObject* obj, int group) {
    // TODO: confirmar el tipo de m_groups en los bindings de Geode v6 (std::array<short,10>*).
    if (!obj || !obj->m_groups) return false;
    for (int i = 0; i < obj->m_groupCount; ++i)
        if ((*obj->m_groups)[i] == group) return true;
    return false;
}

static std::string levelKey(LevelEditorLayer* lel) {
    // TODO: si el nivel aún no está guardado comparte nombre con otro; aceptable para v1.
    return "groups:" + std::string(lel->m_level->m_levelName);
}

Groups resolveGroups(LevelEditorLayer* lel) {
    auto* mod = Mod::get();
    auto key = levelKey(lel);

    // 1) ¿Ya hay grupos guardados para este nivel? ("m,a,b")
    auto saved = mod->getSavedValue<std::string>(key, "");
    Groups g;
    if (!saved.empty()) {
        int m = 0, a = 0, b = 0;
        if (std::sscanf(saved.c_str(), "%d,%d,%d", &m, &a, &b) == 3) g = {m, a, b};
        if (g.valid() && m != a && a != b && m != b) return g;
    }

    // 2) Buscar 3 grupos libres desde 9990 hacia abajo.
    std::set<int> used;
    for (auto* obj : CCArrayExt<GameObject*>(lel->m_objects))
        for (int i = 0; obj && obj->m_groups && i < obj->m_groupCount; ++i)
            used.insert((*obj->m_groups)[i]);

    int pick = 9990;
    auto next = [&] {
        while (pick > 1 && used.count(pick)) --pick;
        return pick--;
    };
    g = {next(), next(), next()};
    mod->setSavedValue<std::string>(key, std::format("{},{},{}", g.marker, g.motionA, g.motionB));
    return g;
}

std::size_t clearDecorations(LevelEditorLayer* lel, Groups const& g) {
    std::vector<GameObject*> victims;
    for (auto* obj : CCArrayExt<GameObject*>(lel->m_objects))
        if (hasGroup(obj, g.marker)) victims.push_back(obj);
    // TODO: confirmar el significado del 2º parámetro de removeObject (aquí: sin registrar undo).
    for (auto* obj : victims) lel->removeObject(obj, true);
    return victims.size();
}

}  // namespace autodeco
