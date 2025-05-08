// === TranspositionTable.hpp ===
#ifndef TRANSPOSITIONTABLE_HPP
#define TRANSPOSITIONTABLE_HPP

#include <vector>
#include <cstdint>
#include "Move.hpp"
#include "Board.hpp"

namespace ai {

class TranspositionTable {
public:
    enum Flag { EXACT, LOWERBOUND, UPPERBOUND };

    struct Entry {
        uint64_t key   = 0;
        int32_t  depth = -1;
        int32_t  value = 0;
        Move     bestMove;
        Flag     flag  = EXACT;
        // Optional: timestamp or nodeCount
    };

    TranspositionTable(size_t megabytes = 64) {
        size_t entries = (megabytes * 1024ULL * 1024ULL) / sizeof(Entry);
        size_t sz = 1;
        while (sz < entries) sz <<= 1;
        table.resize(sz);
        mask = sz - 1;
    }

    Entry* probe(uint64_t key) {
        return &table[key & mask];
    }

    void store(uint64_t key, int depth, int value,
               const Move& bestMove, Flag flag) {
        Entry& e = table[key & mask];
        // Replacement: prefer deeper nodes
        if (e.depth <= depth) {
            e.key      = key;
            e.depth    = depth;
            e.value    = value;
            e.bestMove = bestMove;
            e.flag     = flag;
        }
    }

private:
    std::vector<Entry> table;
    size_t mask;
};

} // namespace ai

#endif // TRANSPOSITIONTABLE_HPP