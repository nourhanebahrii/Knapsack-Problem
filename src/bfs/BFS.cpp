#include "BFS.h"
#include <queue>
#include <chrono>
#include <algorithm>

using namespace std;

struct Node {
    int level;
    int weight;
    int profit;
    int path;   // Dernier objet pris (position dans paths), -1 si aucun.
};

// Chaque objet pris est memorise une seule fois, avec un lien vers le
// precedent. Cela evite de copier un vector dans chaque noeud de la Queue.
struct PathEntry {
    int item;
    int parent;
};

BFSResult solveBFS(
    const Knapsack& knapsack,
    int timeLimitMs,
    size_t maxGeneratedNodes,
    size_t maxQueueSize
) {
    BFSResult result;
    result.bestProfit = 0;
    result.completed = false;

    if (knapsack.n < 0 ||
        knapsack.capacity < 0 ||
        knapsack.items.size() != static_cast<size_t>(knapsack.n)) {
        return result;
    }

    auto start = chrono::steady_clock::now();

    queue<Node> q;
    vector<PathEntry> paths;

    Node initial = {0, 0, 0, -1};
    q.push(initial);

    size_t generatedNodes = 1;
    bool limitReached = false;
    int bestPath = -1;

    while (!q.empty()) {

        // Verifier la limite de temps.
        double elapsed = chrono::duration<double, milli>(
            chrono::steady_clock::now() - start
        ).count();

        if (elapsed >= timeLimitMs) {
            limitReached = true;
            break;
        }

        Node current = q.front();
        q.pop();

        if (current.level == knapsack.n) {
            continue;
        }

        const Item& item = knapsack.items[current.level];

        // Possibilite 1 : ne pas prendre l'objet.
        if (generatedNodes >= maxGeneratedNodes ||
            q.size() >= maxQueueSize) {
            limitReached = true;
            break;
        }

        Node exclude = current;
        exclude.level++;

        q.push(exclude);
        generatedNodes++;

        // Possibilite 2 : prendre l'objet.
        if (item.weight <= knapsack.capacity - current.weight) {

            if (generatedNodes >= maxGeneratedNodes ||
                q.size() >= maxQueueSize) {
                limitReached = true;
                break;
            }

            PathEntry entry = {item.index, current.path};
            paths.push_back(entry);

            Node include = current;
            include.level++;
            include.weight += item.weight;
            include.profit += item.profit;
            include.path = static_cast<int>(paths.size()) - 1;

            // Evaluer la solution des sa generation.
            if (include.profit > result.bestProfit) {
                result.bestProfit = include.profit;
                bestPath = include.path;
            }

            q.push(include);
            generatedNodes++;
        }
    }

    // Reconstruire la meilleure solution trouvee.
    for (int p = bestPath; p != -1; p = paths[p].parent) {
        result.selectedItems.push_back(paths[p].item);
    }
    reverse(result.selectedItems.begin(), result.selectedItems.end());

    // Sans limite atteinte, la boucle n'a fini que parce que la Queue est vide.
    result.completed = !limitReached;

    return result;
}
