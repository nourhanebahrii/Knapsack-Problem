
#ifndef CSV_READER_H
#define CSV_READER_H

#include "Structures.h"
#include <string>
#include <vector>

bool loadDataset(
    const std::string& instancesFile,
    const std::string& itemsFile,
    std::vector<Knapsack>& knapsacks
);

#endif
