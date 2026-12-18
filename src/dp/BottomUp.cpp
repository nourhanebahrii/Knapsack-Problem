#include "BottomUp.h"
#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>

using namespace std;

Result solveBottomUp(const Knapsack& k) {

    int n = k.n;
    int W = k.capacity;
    if (n < 0 || W < 0 || k.items.size() != static_cast<size_t>(n))
        throw invalid_argument("Invalid knapsack dimensions");
    // Use the same pre-allocation budget as experiments/verify/dp_check.cpp.
    if ((n + 1LL) * (W + 1LL) > 600000LL)
        throw length_error("CELL_LIMIT");

    // Copy and sort items by their index
    vector<Item> items = k.items;

    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {
             return a.index < b.index;
         });

    // Create the DP table
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Initialize the first row
    for (int w = 0; w <= W; w++) {
        dp[0][w] = 0;
    }

    // Fill the DP table
    for (int i = 1; i <= n; i++) {

        for (int w = 0; w <= W; w++) {

            if (items[i - 1].weight > w) {

                dp[i][w] = dp[i - 1][w];

            } else {

                dp[i][w] = max(
                    items[i - 1].profit +
                    dp[i - 1][w - items[i - 1].weight],

                    dp[i - 1][w]
                );
            }
        }
    }

    // Store the result
    Result result;
    result.maxProfit = dp[n][W];

    // Reconstruct selected items
    int w = W;

    for (int i = n; i >= 1; i--) {

        if (dp[i][w] != dp[i - 1][w]) {

            result.selectedItems.push_back(items[i - 1].index);

            w -= items[i - 1].weight;
        }
    }

    reverse(result.selectedItems.begin(),
            result.selectedItems.end());

    return result;
}
