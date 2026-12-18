#include "Structures.h"
#include "csvReader.h"
#include "FractionalKnapsack.h"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

const string STRATEGIES[] = {
    "Highest Value First",
    "Lowest Weight First",
    "Highest Value-to-Weight Ratio First"
};

string csvQuote(const string& value) {
    string result = "\"";
    for (char c : value) {
        if (c == '"') result += "\"\"";
        else result += c;
    }
    result += "\"";
    return result;
}

int main(int argc, char* argv[]) {
    // Usage: FractionalKnapsack.exe [dataset_root] [number_of_repetitions]
    string datasetRoot = (argc >= 2) ? argv[1] : "knapsack_dataset_students";
    int repetitions = (argc >= 3) ? atoi(argv[2]) : 3;
    if (repetitions < 1) repetitions = 1;

    const int sizes[] = {
        10, 20, 30, 50, 75, 100, 150, 250, 400,
        650, 1000, 1600, 2500, 4000, 10000
    };

    ofstream results("greedy_results.csv");
    ofstream selections("greedy_selections.csv");

    if (!results.is_open() || !selections.is_open()) {
        cerr << "Cannot create output CSV files." << endl;
        return 1;
    }

    results << "instance_id,family,n,capacity,strategy,avg_time_ms,total_profit,total_weight\n";
    selections << "instance_id,family,n,strategy,item_index,item_weight,item_profit,fraction,taken_weight,gained_profit\n";

    cout << fixed << setprecision(6);
    cout << "Fractional Knapsack - Member 4" << endl;
    cout << "Repetitions per strategy: " << repetitions << endl;

    int totalInstances = 0;
    bool failed = false;

    for (int size : sizes) {
        string folder = datasetRoot + "/knapsack_n";
        if (size < 10) folder += "000" + to_string(size);
        else if (size < 100) folder += "00" + to_string(size);
        else if (size < 1000) folder += "0" + to_string(size);
        else folder += to_string(size);

        string suffix = folder.substr(folder.find("knapsack_n") + 10);
        string instancesFile = folder + "/instances_n" + suffix + ".csv";
        string itemsFile = folder + "/items_n" + suffix + ".csv";

        vector<Knapsack> knapsacks;
        if (!loadDataset(instancesFile, itemsFile, knapsacks)) {
            cerr << "Skipping dataset size " << size << endl;
            failed = true;
            continue;
        }

        cout << "\nDataset n = " << size
             << " | instances = " << knapsacks.size() << endl;

        for (const Knapsack& knapsack : knapsacks) {
            for (const string& strategy : STRATEGIES) {
                double elapsedTotal = 0.0;
                FractionalSolution solution;

                for (int run = 0; run < repetitions; ++run) {
                    auto start = Clock::now();
                    solution = solveFractionalKnapsack(knapsack, strategy);
                    auto finish = Clock::now();

                    elapsedTotal += chrono::duration<double, milli>(
                        finish - start
                    ).count();
                }

                double averageTime = elapsedTotal / repetitions;

                results
                    << csvQuote(knapsack.id) << ","
                    << csvQuote(knapsack.family) << ","
                    << knapsack.n << ","
                    << knapsack.capacity << ","
                    << csvQuote(strategy) << ","
                    << setprecision(16) << averageTime << ","
                    << setprecision(16) << solution.totalProfit << ","
                    << setprecision(16) << solution.totalWeight << "\n";

                for (const SelectedItem& selected : solution.selectedItems) {
                    selections
                        << csvQuote(knapsack.id) << ","
                        << csvQuote(knapsack.family) << ","
                        << knapsack.n << ","
                        << csvQuote(strategy) << ","
                        << selected.index << ","
                        << selected.weight << ","
                        << selected.profit << ","
                        << setprecision(16) << selected.fraction << ","
                        << setprecision(16) << selected.takenWeight << ","
                        << setprecision(16) << selected.gainedProfit << "\n";
                }
            }
            ++totalInstances;
        }
    }

    results.close();
    selections.close();

    if (!results || !selections || failed || totalInstances != 15000) {
        cerr << "Incomplete run: check the input path, row counts and free disk space." << endl;
        return 2;
    }
    cout << "\nCompleted instances: " << totalInstances << endl;
    cout << "Generated: greedy_results.csv" << endl;
    cout << "Generated: greedy_selections.csv" << endl;
    cout << "Run plot_results.py to generate the graphs." << endl;

    return 0;
}
