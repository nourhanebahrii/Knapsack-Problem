#include "csvReader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <utility>

using namespace std;

// Séparer une ligne CSV en colonnes.
vector<string> splitCSV(const string& line) {

    vector<string> columns;
    stringstream ss(line);
    string cell;

    while (getline(ss, cell, ',')) {
        columns.push_back(cell);
    }

    return columns;
}

bool loadDataset(
    const string& instancesFile,
    const string& itemsFile,
    vector<Knapsack>& knapsacks
) {

    knapsacks.clear();

    unordered_map<string, size_t> positions;

    string line;

    // Lire le fichier des instances.
    ifstream instanceCSV(instancesFile);

    if (!instanceCSV.is_open()) {
        cerr << "Cannot open: " << instancesFile << endl;
        return false;
    }

    getline(instanceCSV, line);

    while (getline(instanceCSV, line)) {

        if (line.empty()) {
            continue;
        }

        vector<string> col = splitCSV(line);

        if (col.size() != 5) {
            cerr << "Invalid instance row." << endl;
            return false;
        }

        Knapsack k;

        try {
            k.id = col[0];
            k.family = col[1];
            k.n = stoi(col[2]);
            k.replicate = stoi(col[3]);
            k.capacity = stoi(col[4]);
        }
        catch (...) {
            cerr << "Invalid instance data." << endl;
            return false;
        }

        if (k.n < 0 || k.capacity < 0 ||
            positions.find(k.id) != positions.end()) {
            cerr << "Invalid or duplicate instance." << endl;
            return false;
        }

        positions[k.id] = knapsacks.size();

        k.items.reserve(k.n);

        knapsacks.push_back(std::move(k));
    }

    instanceCSV.close();

    // Lire le fichier des objets.
    ifstream itemsCSV(itemsFile);

    if (!itemsCSV.is_open()) {
        cerr << "Cannot open: " << itemsFile << endl;
        return false;
    }

    getline(itemsCSV, line);

    while (getline(itemsCSV, line)) {

        if (line.empty()) {
            continue;
        }

        vector<string> col = splitCSV(line);

        if (col.size() != 4) {
            cerr << "Invalid item row." << endl;
            return false;
        }

        string id = col[0];

        unordered_map<string, size_t>::iterator it =
            positions.find(id);

        if (it == positions.end()) {
            cerr << "Unknown instance: " << id << endl;
            return false;
        }

        Item item;

        try {
            item.index = stoi(col[1]);
            item.weight = stoi(col[2]);
            item.profit = stoi(col[3]);
        }
        catch (...) {
            cerr << "Invalid item data." << endl;
            return false;
        }

        if (item.index < 1 || item.weight < 0) {
            cerr << "Invalid item values." << endl;
            return false;
        }

        knapsacks[it->second].items.push_back(item);
    }

    itemsCSV.close();

    // Vérifier les objets de chaque instance.
    for (size_t i = 0; i < knapsacks.size(); i++) {

        const Knapsack& k = knapsacks[i];

        if (k.items.size() != static_cast<size_t>(k.n)) {
            cerr << "Incorrect number of items for "
                 << k.id << endl;
            return false;
        }

        vector<bool> indexes(k.n + 1, false);

        for (size_t j = 0; j < k.items.size(); j++) {

            int index = k.items[j].index;

            if (index > k.n || indexes[index]) {
                cerr << "Invalid or duplicate item index for "
                     << k.id << endl;
                return false;
            }

            indexes[index] = true;
        }
    }

    return true;
}
