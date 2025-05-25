//
// Created by xaninhozzz on 5/22/25.
//

#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

/**
 * @brief Represents a pallet with ID, weight, and profit.
 */
struct Pallet {
    int id;
    int weight;
    int profit;
};

/**
 * @brief Represents the truck and its maximum capacity.
 */
struct Truck {
    int capacity;
};

/**
 * @brief Represents a solution to the pallet selection problem.
 */
struct Solution {
    int totalProfit = 0;
    std::vector<int> pallets; // IDs of selected pallets
};

/**
 * @brief Loads truck and pallet data from CSV files.
 *
 * Parses truck capacity and pallet information from two CSV files
 * and fills the corresponding data structures.
 *
 * @param truckFilePath Path to the truck CSV file.
 * @param palletsFilePath Path to the pallets CSV file.
 * @param truck Reference to a Truck object to populate.
 * @param pallets Reference to a vector of Pallets to populate.
 * @return True if both files were successfully parsed; false otherwise.
 *
 * @complexity O(n), where n is the number of pallets in the file.
 */
bool parseDataset(const std::string& truckFilePath, const std::string& palletsFilePath, Truck& truck, std::vector<Pallet>& pallets);

#endif //DATA_H
