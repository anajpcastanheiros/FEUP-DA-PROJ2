// PerformanceEvaluator.h
#ifndef PERFORMANCEEVALUATOR_H
#define PERFORMANCEEVALUATOR_H

#include <string>
#include <vector>
#include "Algorithms.h"

struct PerformanceResult {
    std::string algorithmName;
    std::string datasetName;
    double executionTime;       // seconds
    unsigned long long profit;  // solution value
    size_t palletsCount;        // solution size
};

PerformanceResult timeAndLogAlgorithm(
    const std::string& algoName,
    const std::string& datasetName,
    Solution (*algoFunc)(const Truck&, const std::vector<Pallet>&),
    const Truck& truck,
    const std::vector<Pallet>& pallets);

#endif // PERFORMANCEEVALUATOR_H
