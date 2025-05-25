
// Created by anacastanheiros on 5/24/25.
//
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Algorithms.h"

struct PerformanceResult {
    std::string algorithmName;
    std::string datasetName;
    double executionTime;      // seconds
    unsigned long long profit; // output metric
    size_t palletsCount;       // output metric
};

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

    // Write to timing log
    std::ofstream file("../results/timing.csv", std::ios::app);
    if (file.is_open()) {
        file << algoName << ","
             << datasetName << ","
             << duration << ","
             << sol.totalProfit << ","
             << sol.pallets.size() << "\n";
        file.close();
    } else {
        std::cerr << "Error: could not open results/timing.csv for writing.\n";
    }

    // Write to main results.csv (used by Python scripts)
    std::ofstream out("results.csv", std::ios::app); // append mode
    if (out.tellp() == 0) { // file is empty, write header
        out << "Algorithm,Pallets,Capacity,Profit,Time(ms)\n";
    }
    out << algoName << "," 
        << pallets.size() << "," 
        << truck.capacity << "," 
        << sol.totalProfit << "," 
        << (duration * 1000) << "\n";

    return result;
}
