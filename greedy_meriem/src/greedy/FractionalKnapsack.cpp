#include "FractionalKnapsack.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

FractionalSolution solveFractionalKnapsack(
    const Knapsack& knapsack,
    const string& strategy
) {
    if (strategy != "Highest Value First" &&
        strategy != "Lowest Weight First" &&
        strategy != "Highest Value-to-Weight Ratio First") {
        throw invalid_argument("Unknown greedy strategy: " + strategy);
    }

    vector<Item> items = knapsack.items;

    // Define the order according to the selected greedy strategy.
    sort(items.begin(), items.end(),
        [&strategy](const Item& a, const Item& b) {
            if (strategy == "Highest Value First") {
                if (a.profit != b.profit) return a.profit > b.profit;
            }
            else if (strategy == "Lowest Weight First") {
                if (a.weight != b.weight) return a.weight < b.weight;
                // At equal weight, take the more profitable item first.
                if (a.profit != b.profit) return a.profit > b.profit;
            }
            else {
                // A zero-weight item with positive profit has infinite ratio.
                double ra = (a.weight == 0)
                    ? (a.profit > 0 ? INFINITY : -INFINITY)
                    : static_cast<double>(a.profit) / a.weight;
                double rb = (b.weight == 0)
                    ? (b.profit > 0 ? INFINITY : -INFINITY)
                    : static_cast<double>(b.profit) / b.weight;

                if (ra != rb) return ra > rb;
            }

            return a.index < b.index; // deterministic tie-breaking
        }
    );

    FractionalSolution solution;
    solution.strategy = strategy;
    solution.totalProfit = 0.0;
    solution.totalWeight = 0.0;

    double remainingCapacity = static_cast<double>(knapsack.capacity);

    for (const Item& item : items) {
        if (item.profit <= 0) continue;

        // Zero-weight positive-profit items can be taken even if capacity is zero.
        if (item.weight == 0) {
            solution.selectedItems.push_back({
                item.index, item.weight, item.profit,
                1.0, 0.0, static_cast<double>(item.profit)
            });
            solution.totalProfit += item.profit;
            continue;
        }

        if (remainingCapacity <= 0.0) continue;
        if (item.weight < 0) continue;

        double fraction = min(
            1.0,
            remainingCapacity / static_cast<double>(item.weight)
        );

        if (fraction <= 0.0) continue;

        double takenWeight = fraction * item.weight;
        double gainedProfit = fraction * item.profit;

        solution.selectedItems.push_back({
            item.index,
            item.weight,
            item.profit,
            fraction,
            takenWeight,
            gainedProfit
        });

        solution.totalWeight += takenWeight;
        solution.totalProfit += gainedProfit;
        remainingCapacity = fraction < 1.0 ? 0.0 : remainingCapacity - item.weight;
    }

    return solution;
}
