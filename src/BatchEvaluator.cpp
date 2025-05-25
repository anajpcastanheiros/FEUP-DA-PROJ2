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
void runBatchEvaluation(const vector<string>& datasetIds, int repetitions) {
    for (const string& datasetId : datasetIds) {
        string formattedId = (stoi(datasetId) < 10 ? "0" + datasetId : datasetId);
        string basePath = (stoi(datasetId) >= 1 && stoi(datasetId) <= 4) ? "../data/datasets/" : "../data/datasets-extra/";
        string truckFilePath = basePath + "TruckAndPallets_" + formattedId + ".csv";
        string palletsFilePath = basePath + "Pallets_" + formattedId + ".csv";

        Truck truck;
        vector<Pallet> pallets;

        if (!parseDataset(truckFilePath, palletsFilePath, truck, pallets)) {
            cerr << "Failed to load dataset " << datasetId << "\n";
            continue;
        }

        cout << "Evaluating Dataset " << datasetId << "...\n";

        vector<pair<string, Solution (*)(const Truck&, const vector<Pallet>&)>> algorithms = {
            {"BruteForce", runBruteForce},
            {"BruteForceBacktracking", runBruteForceBacktracking},
            {"DynamicProgramming", runDynamicProgramming},
            {"Greedy", runGreedy}
        };

        for (const auto& [name, func] : algorithms) {
            if ((name == "BruteForce" && pallets.size() > 20) ||
                (name == "BruteForceBacktracking" && pallets.size() > 100)) {
                cout << " - Skipping " << name << " for dataset with " << pallets.size() << " pallets (exceeds limit).\n";
                continue;
            }

            for (int i = 0; i < repetitions; ++i) {
                cout << " - " << name << " (Run " << (i + 1) << ")\n";

                PerformanceResult result = timeAndLogAlgorithm(name, "Pallets_" + formattedId, func, truck, pallets);

                cout << "    Time: " << result.executionTime << " s | Profit: " << result.profit << "\n";
            }
        }
    }
}
