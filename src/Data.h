//
// Created by xaninhozzz on 5/22/25.
//

#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

struct Pallet {
    int id;
    int weight;
    int profit;
};

struct Truck {
    int capacity;
};

struct Solution {
    int totalProfit = 0;
    std::vector<int> pallets; // IDs of selected pallets
};

bool parseDataset(const std::string& truckFilePath, const std::string& palletsFilePath, Truck& truck, std::vector<Pallet>& pallets);

#endif //DATA_H
