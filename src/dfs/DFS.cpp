#include "DFS.h"
#include <algorithm>
#include <utility>

namespace {
struct Search {
    const Knapsack& k;
    std::uint64_t limit;
    Solution best;
    std::vector<int> path;

    Search(const Knapsack& problem, std::uint64_t budget)
        : k(problem), limit(budget), path(k.items.size()) {
        best.selectedItems.reserve(path.size());
        best.bufferBytes = (path.capacity() + best.selectedItems.capacity()) * sizeof(int);
    }

    bool enter(std::size_t frames) {
        if (limit && best.nodes == limit) {
            best.complete = false;
            return false;
        }
        ++best.nodes;
        best.peakFrames = std::max(best.peakFrames, frames);
        return true;
    }

    void save(long long weight, long long profit, int count) {
        if (profit > best.maxProfit) {
            best.maxProfit = profit;
            best.totalWeight = weight;
            best.selectedItems.assign(path.begin(), path.begin() + count);
        }
    }

    void visit(int i, long long weight, long long profit, int count) {
        if (!enter(i + 1)) return;
        if (i == k.n) {
            save(weight, profit, count);
            return;
        }
        const Item& item = k.items[i];
        if (weight + item.weight <= k.capacity) {
            path[count] = item.index;
            visit(i + 1, weight + item.weight, profit + item.profit, count + 1);
            if (!best.complete) return;
        } else {
            ++best.pruned;
        }
        // Only the first count IDs belong to this path. Ignore the rest.
        visit(i + 1, weight, profit, count);
    }
};

struct State {
    int i, count;
    long long weight, profit;
};
}

Solution recursiveDFS(const Knapsack& k, std::uint64_t limit) {
    Search search(k, limit);
    search.visit(0, 0, 0, 0);
    return std::move(search.best);
}

Solution iterativeDFS(const Knapsack& k, std::uint64_t limit) {
    Search search(k, limit);
    std::vector<State> stack;
    stack.reserve(k.items.size() + 1);
    stack.push_back({0, 0, 0, 0});
    search.best.bufferBytes += stack.capacity() * sizeof(State);

    while (!stack.empty() && search.enter(stack.size())) {
        State s = stack.back();
        stack.pop_back();
        if (s.i == k.n) {
            search.save(s.weight, s.profit, s.count);
            continue;
        }
        const Item& item = k.items[s.i];
        // Push skip first so take runs first. Pending states need only a prefix.
        stack.push_back({s.i + 1, s.count, s.weight, s.profit});
        if (s.weight + item.weight <= k.capacity) {
            search.path[s.count] = item.index;
            stack.push_back({s.i + 1, s.count + 1, s.weight + item.weight,
                             s.profit + item.profit});
        } else {
            ++search.best.pruned;
        }
    }
    return std::move(search.best);
}
