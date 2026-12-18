#ifndef TOPDOWN_H
#define TOPDOWN_H

#include "Structures.h"
#include <vector>

struct TopDownResult {
    int maxProfit;
    std::vector<int> selectedItems;
};

TopDownResult solveTopDown(const Knapsack& k);

#endif
