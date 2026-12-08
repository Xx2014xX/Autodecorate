#pragma once
#include <cstdint>

namespace autodeco {

// splitmix64: determinista, mismo seed => mismo resultado.
class Rng {
public:
    explicit Rng(std::uint32_t seed) : m_s(seed * 0x9E3779B97F4A7C15ull + 0xBF58476D1CE4E5B9ull) {}

    std::uint64_t next() {
        m_s += 0x9E3779B97F4A7C15ull;
        std::uint64_t z = m_s;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    float unit() { return static_cast<float>(next() >> 40) / 16777216.f; }
    float range(float a, float b) { return a + (b - a) * unit(); }
    int irange(int a, int b) { return a + static_cast<int>(next() % static_cast<std::uint64_t>(b - a + 1)); }
    bool chance(float p) { return unit() < p; }

private:
    std::uint64_t m_s;
};

}  // namespace autodeco
