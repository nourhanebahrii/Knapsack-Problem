#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cstdio>
#include <exception>

#include "Structures.h"
#include "csvReader.h"
#include "BFS.h"

using namespace std;

// Conserver un ancien fichier de resultats sous un nouveau nom.
static bool backupResults(const string& filename) {

    if (!ifstream(filename).good()) {
        return true;
    }

    for (int i = 1; i < 1000; i++) {

        string backup =
            "BFS_results_backup_" + to_string(i) + ".csv";

        if (ifstream(backup).good()) {
            continue;
        }

        if (rename(filename.c_str(), backup.c_str()) != 0) {
            return false;
        }

        cout << "WARNING: previous results kept in " << backup << endl;
        return true;
    }

    return false;
}

// Verifier les IDs, la capacite et le profit d'une solution.
static bool isValidSolution(const Knapsack& k, const BFSResult& result) {

    vector<const Item*> byIndex(k.n + 1, nullptr);

    for (const Item& item : k.items) {
        byIndex[item.index] = &item;
    }

    long long weight = 0;
    long long profit = 0;

    for (int index : result.selectedItems) {

        if (index < 1 || index > k.n || byIndex[index] == nullptr) {
            return false;
        }

        weight += byIndex[index]->weight;
        profit += byIndex[index]->profit;
        byIndex[index] = nullptr;   // Un objet ne peut etre pris qu'une fois.
    }

    return weight <= k.capacity && profit == result.bestProfit;
}

int main() {

    vector<string> folders = {
        "knapsack_n0010",
        "knapsack_n0020",
        "knapsack_n0030",
        "knapsack_n0050",
        "knapsack_n0075",
        "knapsack_n0100",
        "knapsack_n0150",
        "knapsack_n0250",
        "knapsack_n0400",
        "knapsack_n0650",
        "knapsack_n1000",
        "knapsack_n1600",
        "knapsack_n2500",
        "knapsack_n4000",
        "knapsack_n10000"
    };

    const string basePath =
        "knapsack_dataset_students/";

    if (!backupResults("BFS_results.csv")) {
        cout << "Cannot back up BFS_results.csv (is it open in Excel?)" << endl;
        return 1;
    }

    ofstream resultsFile("BFS_results.csv");

    if (!resultsFile.is_open()) {
        cout << "Cannot create BFS_results.csv" << endl;
        return 1;
    }

    resultsFile
        << "folder,instance_id,family,n,max_profit,"
        << "selected_items,time_ms,status" << endl;

    int errors = 0;

    for (size_t f = 0; f < folders.size(); f++) {

        string folder = folders[f];
        string suffix = folder.substr(9);

        string instancesFile =
            basePath + folder + "/instances_" + suffix + ".csv";

        string itemsFile =
            basePath + folder + "/items_" + suffix + ".csv";

        vector<Knapsack> knapsacks;

        cout << "\n========== " << folder << " ==========\n";

        if (!loadDataset(instancesFile, itemsFile, knapsacks)) {
            cout << "Dataset loading failed: " << folder << endl;
            errors++;
            continue;
        }

        cout << "Instances loaded: " << knapsacks.size() << endl;

        int processed = 0;
        double totalTime = 0;

        for (size_t i = 0; i < knapsacks.size(); i++) {

            const Knapsack& k = knapsacks[i];

            cout << "\nInstance "
                 << i + 1 << " / " << knapsacks.size()
                 << " : " << k.id << endl;

            cout << "Number of items: " << k.items.size() << endl;
            cout << "n = " << k.n << endl;

            BFSResult result;

            auto start = chrono::steady_clock::now();

            try {
                result = solveBFS(k);
            }
            catch (const exception& e) {
                cout << "ERROR: BFS failed for " << k.id
                     << ": " << e.what() << endl;
                errors++;
                continue;
            }

            auto end = chrono::steady_clock::now();

            double timeMs =
                chrono::duration<double, milli>(end - start).count();

            totalTime += timeMs;

            cout << "Best profit: " << result.bestProfit << endl;
            cout << "Selected items: ";

            for (size_t j = 0; j < result.selectedItems.size(); j++) {
                cout << result.selectedItems[j] << " ";
            }

            cout << endl;

            cout << "Execution time: " << timeMs << " ms" << endl;

            if (!isValidSolution(k, result)) {
                cout << "ERROR: invalid solution for " << k.id << endl;
                errors++;
                continue;
            }

            ostringstream selectedItems;

            for (size_t j = 0; j < result.selectedItems.size(); j++) {

                if (j > 0) {
                    selectedItems << ";";
                }

                selectedItems << result.selectedItems[j];
            }

            resultsFile
                << folder << ","
                << k.id << ","
                << k.family << ","
                << k.n << ","
                << result.bestProfit << ","
                << "\"" << selectedItems.str() << "\","
                << fixed << setprecision(6) << timeMs << ","
                << (result.completed ? "PROCESSED" : "LIMIT_REACHED")
                << endl;

            resultsFile.flush();

            if (!resultsFile.good()) {
                cout << "ERROR: Cannot write to BFS_results.csv" << endl;
                return 1;
            }
            else {
                cout << "Result saved to BFS_results.csv" << endl;
            }

            processed++;
        }

        double averageTime = 0;

        if (processed > 0) {
            averageTime = totalTime / processed;
        }

        cout << "\nDataset finished: " << folder << endl;
        cout << "Instances processed: " << processed << endl;
        cout << "Average time: " << averageTime << " ms" << endl;
    }

    resultsFile.close();

    if (errors > 0) {
        cout << "\nFinished with " << errors << " error(s)." << endl;
        return 1;
    }

    cout << "\nAll datasets finished!" << endl;

    return 0;
}
