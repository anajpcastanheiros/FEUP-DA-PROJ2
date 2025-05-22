//
// Created by xaninhozzz on 5/22/25.
//

#include "Algorithms.h"
#include <iostream>

Solution runBruteForce(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "\n Running Brute-Force algorithm...\n";

    const unsigned int n = pallets.size();
    if (n > 20) {
        std::cerr << "Too many pallets for brute-force (n > 20).\n";
        return {};
    }

    unsigned int values[20], weights[20];
    bool usedItems[20] = {};

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

    unsigned int maxWeight = truck.capacity;
    unsigned int maxValue = 0;

    bool curCandidate[20] = {};
    bool foundSol = false;

    while (true) {
        unsigned int totalValue = 0;
        unsigned int totalWeight = 0;

        for (unsigned int k = 0; k < n; k++) {
            if (curCandidate[k]) {
                totalValue += values[k];
                totalWeight += weights[k];
            }
        }

        if (totalWeight <= maxWeight) {
            if (!foundSol || totalValue > maxValue) {
                foundSol = true;
                maxValue = totalValue;
                for (unsigned int k = 0; k < n; k++) {
                    usedItems[k] = curCandidate[k];
                }
            }
        }

        // Generate next candidate
        unsigned int curIndex = 0;
        while (curCandidate[curIndex]) {
            curCandidate[curIndex] = false;
            curIndex++;
            if (curIndex == n) break;
        }
        if (curIndex == n) break;
        curCandidate[curIndex] = true;
    }

    // Convert to Solution
    Solution sol;
    sol.totalProfit = maxValue;
    for (unsigned int i = 0; i < n; ++i) {
        if (usedItems[i]) {
            sol.pallets.push_back(pallets[i].id);
        }
    }

    return sol;
}

void backtrackHelper(
    const Truck& truck,
    const std::vector<Pallet>& pallets,
    int index,
    int currentWeight,
    int currentProfit,
    std::vector<int>& currentSet,
    int& bestProfit,
    std::vector<int>& bestSet
) {
    if (index == pallets.size()) {
        if (currentWeight <= truck.capacity && currentProfit > bestProfit) {
            bestProfit = currentProfit;
            bestSet = currentSet;
        }
        return;
    }

    // Try including this pallet
    if (currentWeight + pallets[index].weight <= truck.capacity) {
        currentSet.push_back(pallets[index].id);
        backtrackHelper(truck, pallets, index + 1,
                        currentWeight + pallets[index].weight,
                        currentProfit + pallets[index].profit,
                        currentSet, bestProfit, bestSet);
        currentSet.pop_back();
    }

    // Try excluding this pallet
    backtrackHelper(truck, pallets, index + 1,
                    currentWeight, currentProfit,
                    currentSet, bestProfit, bestSet);
}

Solution runBruteForceBacktracking(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "\n Running Backtracking Brute-Force algorithm...\n";

    std::vector<int> bestSet, currentSet;
    int bestProfit = 0;

    backtrackHelper(truck, pallets, 0, 0, 0, currentSet, bestProfit, bestSet);

    return { bestProfit, bestSet };
}


Solution runDynamicProgrammingArrayStyle(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "Running Dynamic Programming algorithm...\n";

    const unsigned int n = pallets.size();
    const unsigned int maxWeight = truck.capacity;
    if (n > 100 || maxWeight > 100) {
        std::cerr << "Too many items or too large capacity for static DP (max 100).\n";
        return {};
    }

    unsigned int values[100], weights[100];
    bool usedItems[100] = {};
    unsigned int maxValue[100][101] = {};

    // Fill arrays
    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

    // Step 1: Base case (first item)
    for (unsigned int k = 0; k <= maxWeight; ++k) {
        maxValue[0][k] = (k >= weights[0]) ? values[0] : 0;
    }
    for (unsigned int i = 1; i <= n; ++i) {
        maxValue[i][0] = 0;
    }

    // Step 2: Fill DP table
    for (unsigned int i = 1; i < n; ++i) {
        for (unsigned int k = 1; k <= maxWeight; ++k) {
            if (k < weights[i]) {
                maxValue[i][k] = maxValue[i - 1][k];
            } else {
                unsigned int valWith = maxValue[i - 1][k - weights[i]] + values[i];
                maxValue[i][k] = std::max(valWith, maxValue[i - 1][k]);
            }
        }
    }

    // Step 3: Reconstruct the solution
    for (unsigned int i = 0; i < n; ++i) usedItems[i] = false;

    unsigned int remainingWeight = maxWeight;
    for (int i = n - 1; i > 0; --i) {
        if (remainingWeight == 0) break;
        if (maxValue[i][remainingWeight] != maxValue[i - 1][remainingWeight]) {
            usedItems[i] = true;
            remainingWeight -= weights[i];
        }
    }
    if (remainingWeight >= weights[0]) usedItems[0] = true;

    // Convert to Solution
    Solution sol;
    sol.totalProfit = maxValue[n - 1][maxWeight];
    for (unsigned int i = 0; i < n; ++i)
        if (usedItems[i])
            sol.pallets.push_back(pallets[i].id);
    return sol;
}


// Placeholder for greedy approximation
Solution runGreedy(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "Running Greedy Approximation algorithm...\n";
    // TODO: Implement greedy heuristic
    return {};
}

// Placeholder for ILP (or other advanced method)
Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "Running ILP algorithm...\n";
    // TODO: Implement ILP formulation/solver
    return {};
}
