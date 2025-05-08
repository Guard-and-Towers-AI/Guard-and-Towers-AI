// src/Move.hpp
#ifndef MOVE_HPP
#define MOVE_HPP

#include <cstdint>

namespace ai {

// Einfache Move‐Struktur: from/to in [0…48], splitCount für Stack‐Splits
struct Move {
    uint8_t from   = 0;
    uint8_t to     = 0;
    uint8_t splitCount = 0;

    Move() = default;
    Move(uint8_t f, uint8_t t, uint8_t s)
      : from(f), to(t), splitCount(s) {}

    bool isValid() const {
        // Ein Zug ist valide, wenn er etwas ändert
        return from != to || splitCount != 0;
    }

    bool operator==(Move const& o) const {
        return from == o.from
            && to   == o.to
            && splitCount == o.splitCount;
    }
};

} // namespace ai

#endif // MOVE_HPP
