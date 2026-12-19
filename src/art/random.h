// Random numbers that are always the same for a given seed: the same seed gives
// the same artwork, on the Mac and on the Kobo. (The standard library does not
// promise that for its distributions.)
#pragma once
#include <cstdint>

class Random {
public:
    explicit Random(uint32_t seed) : state(seed) {}

    // From 0 to 1, 1 excluded.
    float unit() { return float(next() >> 40) / float(1 << 24); }

    // From `low` to `high`.
    float between(float low, float high) { return low + (high - low) * unit(); }

    // A whole number from `low` to `high`, both included.
    int integer(int low, int high) { return low + int(next() % uint64_t(high - low + 1)); }

private:
    uint64_t state;

    // SplitMix64: a counter, thoroughly mixed.
    uint64_t next() {
        uint64_t z = (state += 0x9E3779B97F4A7C15u);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9u;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBu;
        return z ^ (z >> 31);
    }
};
