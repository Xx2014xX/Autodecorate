#pragma once
#include <format>
#include <initializer_list>
#include <string>

#include "NativeIds.hpp"

namespace autodeco {

// Construye UN objeto en el formato de guardado nativo: "1,<id>,2,<x>,3,<y>,...;"
class ObjectWriter {
public:
    ObjectWriter(int id, float x, float y) {
        add(1, id);
        add(native::key::kX, x);
        add(native::key::kY, y);
    }
    ObjectWriter& i(int key, int v) { add(key, v); return *this; }
    ObjectWriter& f(int key, float v) { add(key, v); return *this; }
    ObjectWriter& s(int key, std::string const& v) { add(key, v); return *this; }
    ObjectWriter& groups(std::initializer_list<int> gs) {
        std::string v;
        for (int g : gs) {
            if (g <= 0) continue;
            if (!v.empty()) v += '.';
            v += std::to_string(g);
        }
        if (!v.empty()) add(native::key::kGroups, v);
        return *this;
    }
    std::string str() const { return m_s + ";"; }

private:
    template <class T>
    void add(int key, T const& v) {
        if (!m_s.empty()) m_s += ',';
        m_s += std::format("{},{}", key, v);
    }
    std::string m_s;
};

}  // namespace autodeco
