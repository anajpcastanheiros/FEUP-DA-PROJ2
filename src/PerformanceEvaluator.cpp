//
// Created by anacastanheiros on 5/24/25.
//
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Algorithms.h" // your algo functions

struct PerformanceResult {
    std::string algorithmName;
    std::string datasetName;
    double executionTime;      // seconds
    unsigned long long profit; // output metric
    size_t palletsCount;
};

/**
 * @brief Executes a pallet-packing algorithm, times it, and logs the result.
 *
 * Measures how long the provided algorithm takes to run on a given dataset,
 * collects the resulting profit and number of selected pallets,
 * and appends the result to a CSV file for analysis.
 *
 * @param algoName Descriptive name of the algorithm.
 * @param datasetName Name of the dataset used.
 * @param algoFunc Function pointer to the algorithm implementation.
 * @param truck The truck with capacity constraints.
 * @param pallets List of available pallets.
 * @return Struct with execution time, profit, and pallet count.
 *
 * @complexity O(f(n)), where f(n) is the time complexity of the selected algorithm.
 */
PerformanceResult timeAndLogAlgorithm(
    const std::string& algoName,
    const std::string& datasetName,
    Solution (*algoFunc)(const Truck&, const std::vector<Pallet>&),
    const Truck& truck,
    const std::vector<Pallet>& pallets
) {
    auto start = std::chrono::high_resolution_clock::now();
    Solution sol = algoFunc(truck, pallets);
    auto end = std::chrono::high_resolution_clock::now();

    double duration = std::chrono::duration<double>(end - start).count();

    PerformanceResult result;
    result.algorithmName = algoName;
    result.datasetName = datasetName;
    result.executionTime = duration;
    result.profit = sol.totalProfit;
    result.palletsCount = sol.pallets.size();

    // Append to CSV
    std::ofstream file("../results/timing.csv", std::ios::app);
    if (file.is_open()) {
        file << algoName << ","
             << datasetName << ","
             << duration << ","
             << sol.totalProfit << ","
             << sol.pallets.size() << ","
        << pallets.size() << "\n";
        file.close();
    } else {
        std::cerr << "Error: could not open results/timing.csv for writing.\n";
    }

    return result;
}
