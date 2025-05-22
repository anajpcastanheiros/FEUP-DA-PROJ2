//
// Created by xaninhozzz on 5/22/25.
//

#include "Data.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool parseDataset(const std::string& datasetId, Truck& truck, std::vector<Pallet>& pallets) {
    std::string base = "../data/datasets/"; // or adjust to your actual path
    std::ifstream truckFile(base + "TruckAndPallets_" + datasetId + ".csv");
    std::ifstream palletsFile(base + "Pallets_" + datasetId + ".csv");

    if (!truckFile.is_open() || !palletsFile.is_open()) {
        std::cerr << "Error opening dataset files.\n";
        return false;
    }

    std::string line;

    // Read truck capacity
    std::getline(truckFile, line); // Skip header
    if (std::getline(truckFile, line)) {
        std::stringstream ss(line);
        std::string cap, pal;
        std::getline(ss, cap, ',');
        truck.capacity = std::stoi(cap);
    }

    // Read pallets
    pallets.clear();
    std::getline(palletsFile, line); // Skip header
    while (std::getline(palletsFile, line)) {
        std::stringstream ss(line);
        std::string idStr, wStr, pStr;
        std::getline(ss, idStr, ',');
        std::getline(ss, wStr, ',');
        std::getline(ss, pStr, ',');

        Pallet pallet = { std::stoi(idStr), std::stoi(wStr), std::stoi(pStr) };
        pallets.push_back(pallet);
    }

    return true;
}
