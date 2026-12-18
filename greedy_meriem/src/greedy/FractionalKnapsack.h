#ifndef FRACTIONAL_KNAPSACK_H
#define FRACTIONAL_KNAPSACK_H

#include "Structures.h"
#include <string>
#include <vector>

struct SelectedItem {
    int index;
    int weight;
    int profit;
    double fraction;
    double takenWeight;
    double gainedProfit;
};

struct FractionalSolution {
    std::string strategy;
    double totalProfit;
    double totalWeight;
    std::vector<SelectedItem> selectedItems;
};

FractionalSolution solveFractionalKnapsack(
    const Knapsack& knapsack,
    const std::string& strategy
);

#endif
