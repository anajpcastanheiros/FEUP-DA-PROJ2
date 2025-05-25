//
// Created by xaninhozzz on 5/25/25.

#ifndef BATCHEVALUATOR_H
#define BATCHEVALUATOR_H

#include <string>
#include <vector>

// Run batch evaluation over a list of dataset IDs
void runBatchEvaluation(const std::vector<std::string>& datasetIds, int repetitions);

#endif // BATCHEVALUATOR_H