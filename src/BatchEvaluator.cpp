#include "BatchEvaluator.h"
#include "Algorithms.h"
#include "PerformanceEvaluator.h"

#include <iostream>
#include <vector>
#include <string>
#include <functional>

using namespace std;

/**
 * @brief Runs multiple algorithm evaluations across a batch of datasets.
 *
 * For each dataset, this function loads the data, applies several algorithms,
 * measures their performance, and logs the results. Algorithms like brute-force
 * are skipped automatically for large datasets to avoid excessive runtimes.
 *
 * @param datasetIds Vector of dataset IDs (as strings) to evaluate.
 * @param repetitions Number of repetitions for each algorithm to improve timing reliability.
 *
 * @complexity O(m * r * f(n)), where:
 * - m = number of datasets,
 * - r = repetitions per algorithm,
 * - f(n) = time complexity of the algorithm on n pallets.
 */

void runBatchEvaluation(const std::vector<std::pair<std::string, std::string>>& filePairs, int repetitions) {
    for (const auto& [truckFilePath, palletsFilePath] : filePairs) {
        Truck truck;
        std::vector<Pallet> pallets;

        if (!parseDataset(truckFilePath, palletsFilePath, truck, pallets)) {
            std::cerr << "Failed to load: " << truckFilePath << " or " << palletsFilePath << "\n";
            continue;
        }

        std::string datasetName = palletsFilePath.substr(palletsFilePath.find_last_of('/') + 1);

        std::cout << "Evaluating " << datasetName << "...\n";

        std::vector<std::pair<std::string, Solution (*)(const Truck&, const std::vector<Pallet>&)>> algorithms = {
            {"BruteForce", runBruteForce},
            {"BruteForceBacktracking", runBruteForceBacktracking},
            {"DynamicProgramming", runDynamicProgramming},
            {"Greedy", runGreedy}
        };

        for (const auto& [name, func] : algorithms) {
            if ((name == "BruteForce" && pallets.size() > 20) ||
                (name == "BruteForceBacktracking" && pallets.size() > 100)) {
                std::cout << " - Skipping " << name << " (too large)\n";
                continue;
                }

            for (int i = 0; i < repetitions; ++i) {
                PerformanceResult result = timeAndLogAlgorithm(name, datasetName, func, truck, pallets);
                std::cout << " - " << name << " (Run " << (i + 1) << ") -> Time: "
                          << result.executionTime << "s | Profit: " << result.profit << "\n";
            }
        }
    }
}

