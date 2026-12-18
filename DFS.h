#pragma once
#include "Structures.h"
#include <cstdint>

struct Solution {
    long long maxProfit = 0, totalWeight = 0;
    std::vector<int> selectedItems;
    std::uint64_t nodes = 0, pruned = 0;
    std::size_t peakFrames = 0, bufferBytes = 0;
    bool complete = true; // A capped search only returns an incumbent.
};

// Zero means unlimited. Positive limits count feasible nodes, including the root.
Solution recursiveDFS(const Knapsack& k, std::uint64_t limit = 0);
Solution iterativeDFS(const Knapsack& k, std::uint64_t limit = 0);
