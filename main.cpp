#include "DFS.h"
#include "csvReader.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
using namespace std;

void verify(const Knapsack& k, const Solution& s) {
    unordered_map<int,Item> items;
    for (auto item : k.items) items.emplace(item.index, item);
    long long w = 0, p = 0;
    for (int id : s.selectedItems) {
        Item item = items.at(id);
        items.erase(id);
        w += item.weight;
        p += item.profit;
    }
    if (w > k.capacity || w != s.totalWeight || p != s.maxProfit)
        throw runtime_error("Invalid selection: " + k.id);
}

void run(const Knapsack& k, ostream& out, uint64_t limit, int repeats) {
    Solution results[2];
    long long ns[2] = {};
    for (int r = 0; r < repeats; ++r) {
        for (int j = 0; j < 2; ++j) {
            int a = (r + j + k.replicate) % 2;
            auto solve = a == 0 ? recursiveDFS : iterativeDFS;
            auto start = chrono::steady_clock::now();
            Solution s = solve(k, limit);
            auto end = chrono::steady_clock::now();
            ns[a] += chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            results[a] = std::move(s);
        }
    }
    const auto& x = results[0];
    const auto& y = results[1];
    if (x.complete != y.complete || x.nodes != y.nodes || x.pruned != y.pruned ||
        x.maxProfit != y.maxProfit || x.selectedItems != y.selectedItems)
        throw runtime_error("DFS mismatch: " + k.id);
    for (int a = 0; a < 2; ++a) {
        const auto& s = results[a];
        verify(k, s);
        out << k.id << ',' << k.family << ',' << k.n << ',' << k.capacity << ','
            << (a ? "Iterative" : "Recursive") << ',' << (s.complete ? "OK" : "NODE_LIMIT")
            << ',' << limit << ',' << repeats << ',' << double(ns[a])/repeats << ','
            << s.nodes << ',' << s.pruned << ',' << s.peakFrames << ',' << s.bufferBytes
            << ',' << s.maxProfit << ',' << s.totalWeight << ',';
        for (size_t i = 0; i < s.selectedItems.size(); ++i)
            out << (i ? " " : "") << s.selectedItems[i];
        out << '\n';
    }
}

int main(int argc, char** argv) try {
    if (argc < 2) {
        cerr << "Usage: dfs DATA_ROOT [output.csv [n [node_limit [repeats]]]]\n";
        return 1;
    }
    ofstream file;
    if (argc >= 3) {
        file.exceptions(ios::badbit | ios::failbit);
        file.open(argv[2]);
    }
    ostream& out = argc >= 3 ? static_cast<ostream&>(file) : cout;
    out << "id,family,n,capacity,algorithm,status,limit,repeats,mean_ns,nodes,pruned,peak_frames,buffer_bytes,profit,weight,selected_ids\n";
    int target = argc >= 4 ? stoi(argv[3]) : 0;
    int repeats = argc >= 6 ? stoi(argv[5]) : 3;
    if (repeats < 1) throw runtime_error("Invalid repeat count");
    bool found = false;
    for (int n : {10,20,30,50,75,100,150,250,400,650,1000,1600,2500,4000,10000}) {
        if (argc == 2 && n != 10) break;
        if (target && target != n) continue;
        found = true;
        string tag = to_string(n);
        while (tag.size() < 4) tag = "0" + tag;
        tag = "n" + tag;
        string base = string(argv[1]) + "/knapsack_" + tag + "/";
        vector<Knapsack> data;
        if (!loadDataset(base+"instances_"+tag+".csv",base+"items_"+tag+".csv",data)
            || data.empty()) return 2;
        uint64_t budget = argc >= 5 ? stoull(argv[4]) : (n <= 20 ? 0 : 65536);
        for (const auto& k : data) {
            run(k,out,budget,repeats);
            if (argc == 2) break;
        }
        out.flush();
        cerr << "Finished n=" << n << endl;
    }
    if (!found) throw runtime_error("Unknown dataset size");
    if (file.is_open()) file.close();
} catch (const exception& e) {
    cerr << e.what() << endl;
    return 1;
}
