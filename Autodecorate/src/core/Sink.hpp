#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "ObjectWriter.hpp"
#include "Types.hpp"

namespace autodeco {

struct Groups {
    int marker = 0;   // todo lo creado por el mod lleva este grupo (sirve para limpiar)
    int motionA = 0;  // grupo para triggers de movimiento
    int motionB = 0;  // grupo para movimiento inverso / alpha
    bool valid() const { return marker > 0 && motionA > 0 && motionB > 0; }
};

struct BlockDesc {
    float x = 0, y = 0, w = 30, h = 30, rot = 0;
    int channel = 0;  // índice 0..3 dentro de los canales de deco
    int zLayer = native::kZBackground;
    int zOrder = -10;
    int motion = 0;  // 0 = ninguno, 1 = motionA, 2 = motionB
};

struct ParticleReq {
    float x, y;
};

// Acumula objetos validados. NO toca el juego: Decorator se encarga de crearlos.
class Sink {
public:
    Sink(Groups g, std::size_t cap) : m_g(g), m_cap(cap) {}

    Groups const& groups() const { return m_g; }
    bool full() const { return count() >= m_cap; }
    std::size_t count() const { return m_objs.size() + m_particles.size(); }

    bool addBlock(BlockDesc const& d);
    bool addTrigger(ObjectWriter w);  // añade el grupo marker automáticamente
    bool addParticle(float x, float y, std::string const& preset);

    std::string objectString() const;
    std::vector<ParticleReq> const& particles() const { return m_particles; }
    std::size_t blockCount() const { return m_blocks; }
    std::size_t triggerCount() const { return m_triggers; }
    std::size_t rejected() const { return m_rejected; }

private:
    Groups m_g;
    std::size_t m_cap;
    std::vector<std::string> m_objs;
    std::vector<ParticleReq> m_particles;
    std::size_t m_blocks = 0, m_triggers = 0, m_rejected = 0;
};

bool isSafePosition(float x, float y);

}  // namespace autodeco
