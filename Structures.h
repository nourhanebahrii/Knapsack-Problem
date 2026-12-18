
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <vector>

struct Item {
    int index;
    int weight;
    int profit;
};

struct Knapsack {
    std::string id;
    std::string family;
    int n;
    int replicate;
    int capacity;
    std::vector<Item> items;
};

#endif
