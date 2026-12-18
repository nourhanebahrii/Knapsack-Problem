#ifndef BOTTOMUP_H
#define BOTTOMUP_H

#include "Structures.h"
#include <vector>

struct Result {
    int maxProfit;
    std::vector<int> selectedItems;
};

Result solveBottomUp(const Knapsack& k);

#endif
