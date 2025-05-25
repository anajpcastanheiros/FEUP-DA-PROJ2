//
// Created by xaninhozzz on 5/22/25.
//

#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Data.h"

/**
 * @brief Solves the knapsack problem using brute-force by evaluating all combinations.
 *
 * @param truck The truck with weight capacity.
 * @param pallets The list of pallets with weights and profits.
 * @return The optimal solution with maximum profit that fits in the truck.
 *
 * @complexity O(2^n) time, O(n) space (for recursion stack and candidate set), where n is the number of pallets.
 */
Solution runBruteForce(const Truck& truck, const std::vector<Pallet>& pallets);

/**
 * @brief Solves the knapsack problem using brute-force with backtracking to prune invalid paths.
 *
 * @param truck The truck with weight capacity.
 * @param pallets The list of pallets.
 * @return The best valid solution found using backtracking.
 *
 * @complexity O(2^n) time in the worst case, but faster due to pruning, O(n) space (recursion + state)
 */
Solution runBruteForceBacktracking(const Truck& truck, const std::vector<Pallet>& pallets);

/**
 * @brief Solves the knapsack problem using dynamic programming.
 *
 * @param truck The truck with capacity limit.
 * @param pallets The list of pallets.
 * @return The optimal solution computed via dynamic programming.
 *
 * @complexity O(n * W) time, O(n * W) space (DP table), where n is the number of pallets and W is the truck capacity.
 */
Solution runDynamicProgramming(const Truck& truck, const std::vector<Pallet>& pallets);

/**
 * @brief Helper for dynamic programming knapsack implementation.
 *
 * @param values Profit values of each pallet.
 * @param weights Weights of each pallet.
 * @param palletIDs IDs of the pallets.
 * @param n Number of items.
 * @param maxWeight Maximum allowed weight.
 * @param usedItems Output vector marking selected items.
 * @return Maximum profit achievable under weight constraint.
 *
 * @complexity O(n * W) time, O(n * W) space.
 */
unsigned int knapsackDP(const std::vector<unsigned int>& values,
                        const std::vector<unsigned int>& weights,
						const std::vector<unsigned int>& palletIDs,
                        unsigned int n, unsigned int maxWeight,
                        std::vector<bool>& usedItems);

/**
 * @brief Solves the knapsack problem using a greedy heuristic.
 *
 * @param truck The truck with weight capacity.
 * @param pallets The list of pallets.
 * @return An approximate solution using greedy selection.
 *
 * @complexity O(n log n) time  due to sorting by value-to-weight ratio, O(n) space (sorted index list)
 */
Solution runGreedy(const Truck& truck, const std::vector<Pallet>& pallets);

/**
 * @brief Helper function for greedy knapsack selection.
 *
 * @param values Profit values.
 * @param weights Weights of items.
 * @param n Number of items.
 * @param maxWeight Capacity constraint.
 * @param usedItems Output vector indicating chosen items.
 * @return Total profit from selected items.
 *
 * @complexity O(n log n) time, O(n) space.
 */
unsigned int knapsackGreedy(const std::vector<unsigned int>& values,
                            const std::vector<unsigned int>& weights,
                            unsigned int n, unsigned int maxWeight,
                            std::vector<bool>& usedItems);

Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets);

#endif // ALGORITHMS_H
