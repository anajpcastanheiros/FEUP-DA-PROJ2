// PerformanceEvaluator.h
#ifndef PERFORMANCEEVALUATOR_H
#define PERFORMANCEEVALUATOR_H

#include <string>
#include <vector>
#include "Algorithms.h"

/**
 * @brief Holds the performance results of an algorithm run.
 */
struct PerformanceResult {
    std::string algorithmName;
    std::string datasetName;
    double executionTime;       // seconds
    unsigned long long profit;  // solution value
    size_t palletsCount;        // solution size
};

/**
 * @brief Executes an algorithm, times it, and logs the result to a CSV file.
 *
 * Calls the provided algorithm function with the given input,
 * records execution time and solution quality, and logs the results.
 *
 * @param algoName Name of the algorithm.
 * @param datasetName Name of the dataset.
 * @param algoFunc Pointer to the algorithm function to execute.
 * @param truck The truck input.
 * @param pallets The list of pallets.
 * @return A PerformanceResult containing execution time and solution metrics.
 *
 * @complexity O(f(n)) where f(n) is the complexity of the selected algorithm.
 */
PerformanceResult timeAndLogAlgorithm(
    const std::string& algoName,
    const std::string& datasetName,
    Solution (*algoFunc)(const Truck&, const std::vector<Pallet>&),
    const Truck& truck,
    const std::vector<Pallet>& pallets);

#endif // PERFORMANCEEVALUATOR_H
