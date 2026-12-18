#include "TopDown.h"
#include <vector>
#include <algorithm>

using namespace std;

// Recursive function with memoization
int knapsackMemo(
    const vector<Item>& items,
    int i,
    int W,
    vector<vector<int>>& dp,
    vector<vector<bool>>& computed
) {

    // Base case
    if (i == 0 || W == 0) {
        return 0;
    }

    // If already calculated
    if (computed[i][W]) {
        return dp[i][W];
    }

    // Mark as calculated
    computed[i][W] = true;

    // If item is too heavy
    if (items[i - 1].weight > W) {

        dp[i][W] = knapsackMemo(
            items, i - 1, W, dp, computed
        );

    } else {

        // Maximum between taking and not taking the item
        int take = items[i - 1].profit +
            knapsackMemo(
                items, i - 1,
                W - items[i - 1].weight,
                dp, computed
            );

        int notTake = knapsackMemo(
            items, i - 1, W, dp, computed
        );

        dp[i][W] = max(take, notTake);
    }

    return dp[i][W];
}


// Main Top-Down function for the project
TopDownResult solveTopDown(const Knapsack& k) {

    int n = k.n;
    int W = k.capacity;

    // Copy and sort items by index
    vector<Item> items = k.items;

    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {
             return a.index < b.index;
         });

    // Create memoization tables
    vector<vector<int>> dp(
        n + 1, vector<int>(W + 1, 0)
    );

    vector<vector<bool>> computed(
        n + 1, vector<bool>(W + 1, false)
    );

    // Calculate optimal profit
    TopDownResult result;

    result.maxProfit = knapsackMemo(
        items, n, W, dp, computed
    );

    // Reconstruct selected items
    int i = n;
    int w = W;

    while (i > 0 && w > 0) {

        if (items[i - 1].weight <= w) {

            int take = items[i - 1].profit +
                knapsackMemo(
                    items, i - 1,
                    w - items[i - 1].weight,
                    dp, computed
                );

            int notTake = knapsackMemo(
                items, i - 1, w, dp, computed
            );

            if (take > notTake) {

                result.selectedItems.push_back(
                    items[i - 1].index
                );

                w -= items[i - 1].weight;
            }
        }

        i--;
    }

    reverse(
        result.selectedItems.begin(),
        result.selectedItems.end()    
    );

    return result;
}
