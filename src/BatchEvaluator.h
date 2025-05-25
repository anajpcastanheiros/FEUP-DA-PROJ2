//
// Created by xaninhozzz on 5/25/25.

#ifndef BATCHEVALUATOR_H
#define BATCHEVALUATOR_H

#include <string>
#include <vector>

/**
 * @brief Runs performance evaluation of all algorithms over multiple datasets.
 *
 * Loads each dataset, executes each algorithm multiple times, and logs the results.
 * Automatically skips inefficient algorithms when the dataset is too large.
 *
 * @param datasetIds List of dataset identifiers to evaluate.
 * @param repetitions Number of times to repeat each algorithm per dataset.
 *
 * @complexity O(m * r * f(n)), where:
 * - m = number of datasets,
 * - r = repetitions,
 * - f(n) = cost of the algorithm (varies by algorithm and dataset size).
 */
void runBatchEvaluation(const std::vector<std::string>& datasetIds, int repetitions);

#endif // BATCHEVALUATOR_H