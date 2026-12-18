// Build from the repository root
// g++ -std=c++17 -O2 -Isrc/common -Isrc/bfs -Isrc/dfs -Isrc/dp -Igreedy_meriem/src/greedy verify.cpp src/common/csvReader.cpp src/dfs/DFS.cpp src/bfs/BFS.cpp src/dp/TopDown.cpp src/dp/BottomUp.cpp greedy_meriem/src/greedy/FractionalKnapsack.cpp -o verify
// ./verify knapsack_dataset_students
#include "DFS.h"
#include "BFS.h"
#include "BottomUp.h"
#include "TopDown.h"
#include "FractionalKnapsack.h"
#include "csvReader.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
using namespace std;

int oracle(const Knapsack& k) {
    int best = 0;
    for (int mask = 0; mask < (1 << k.n); ++mask) {
        int w = 0, p = 0;
        for (int i = 0; i < k.n; ++i) if (mask & (1 << i)) {
            w += k.items[i].weight;
            p += k.items[i].profit;
        }
        if (w <= k.capacity) best = max(best, p);
    }
    return best;
}

void verify(const Knapsack& k, bool print) {
    const int best = oracle(k);
    auto check = [&](string name, int profit, const vector<int>& ids) {
        int w = 0, p = 0;
        set<int> used;
        for (int id : ids) {
            auto it = find_if(k.items.begin(), k.items.end(), [=](Item i){ return i.index == id; });
            if (it == k.items.end() || !used.insert(id).second) throw runtime_error(name+" invalid ID");
            w += it->weight;
            p += it->profit;
        }
        if (w > k.capacity || p != profit || p != best) throw runtime_error(k.id+" "+name+" failed");
        if (print) {
            cout << name << " profit=" << p << " weight=" << w << " items";
            for (int id : ids) cout << ' ' << id;
            cout << '\n';
        }
    };
    auto rec = recursiveDFS(k);
    auto iter = iterativeDFS(k);
    auto bfs = solveBFS(k);
    auto top = solveTopDown(k);
    auto bottom = solveBottomUp(k);
    if (!rec.complete || !iter.complete || !bfs.completed) throw runtime_error("Incomplete search");
    check("Recursive",rec.maxProfit,rec.selectedItems);
    check("Iterative",iter.maxProfit,iter.selectedItems);
    check("BFS",bfs.bestProfit,bfs.selectedItems);
    check("TopDown",top.maxProfit,top.selectedItems);
    check("BottomUp",bottom.maxProfit,bottom.selectedItems);

    auto sorted = k.items;
    sort(sorted.begin(),sorted.end(),[](Item a,Item b) {
        return 1LL*a.profit*b.weight > 1LL*b.profit*a.weight;
    });
    double opt = 0;
    int left = k.capacity;
    for (auto a : sorted) {
        int w = min(left,a.weight);
        opt += double(w)*a.profit/a.weight;
        left -= w;
    }
    const string ratio = "Highest Value-to-Weight Ratio First";
    for (string rule : vector<string>{"Highest Value First","Lowest Weight First",ratio}) {
        auto r = solveFractionalKnapsack(k,rule);
        set<int> used;
        double w = 0, p = 0;
        for (auto x : r.selectedItems) {
            auto it = find_if(k.items.begin(),k.items.end(),[&](Item a){return a.index==x.index;});
            if (it==k.items.end() || !used.insert(x.index).second || !(x.fraction>0 && x.fraction<=1))
                throw runtime_error(rule+" invalid selection");
            w += it->weight*x.fraction;
            p += it->profit*x.fraction;
        }
        if (w>k.capacity+1e-7 || abs(w-r.totalWeight)>1e-7 || abs(p-r.totalProfit)>1e-7 ||
            p>opt+1e-7 || (rule==ratio && abs(p-opt)>1e-7)) throw runtime_error(rule+" failed");
        if (print) {
            cout << rule << " profit=" << p << " weight=" << w << " items";
            for (auto a:r.selectedItems) cout << ' ' << a.index << '@' << a.fraction;
            cout << '\n';
        }
    }
}

int main(int argc,char** argv) try {
    mt19937 rng(2026);
    for(int t=0;t<500;++t){
        Knapsack k{to_string(t),"random",int(rng()%13),1,int(rng()%51),{}};
        for(int i=1;i<=k.n;++i) k.items.push_back({i,1+int(rng()%20),int(rng()%40)});
        shuffle(k.items.begin(),k.items.end(),rng);
        verify(k,false);
    }
    cout << "500 small randomized cases passed.\n";
    if(argc>1){
        string path=string(argv[1])+"/knapsack_n0010/";
        vector<Knapsack> data;
        if(!loadDataset(path+"instances_n0010.csv",path+"items_n0010.csv",data)||data.empty())
            throw runtime_error("Check dataset path");
        cout << data.front().id << '\n';
        verify(data.front(),true);
    }
} catch(const exception& e) {cerr << e.what() << '\n';return 1;}
