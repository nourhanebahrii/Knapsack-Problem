#ifndef BFS_H
#define BFS_H

#include "Structures.h"
#include <vector>
#include <cstddef>

struct BFSResult {
    int bestProfit;
    std::vector<int> selectedItems;
    bool completed;
};

BFSResult solveBFS(
    const Knapsack& knapsack,
    int timeLimitMs = 10000,
    size_t maxGeneratedNodes = 4000000,
    size_t maxQueueSize = 2000000
);
#endif
