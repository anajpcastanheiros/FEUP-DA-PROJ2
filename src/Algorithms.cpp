//
// Created by xaninhozzz on 5/22/25.
//

#include "Algorithms.h"
#include <iostream>
#include <functional>

Solution runBruteForce(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "\n Running Brute-Force algorithm...\n";

    const unsigned int n = pallets.size();

    std::vector<unsigned long long> values(n);
	std::vector<unsigned int> weights(n);

    std::vector<bool> usedItems(n, false), curCandidate(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

	for (unsigned int i = 0; i < n; ++i) {
    std::cout << "Pallet ID: " << pallets[i].id
              << " Weight: " << pallets[i].weight
              << " Profit: " << pallets[i].profit << "\n";
	}

    unsigned long long maxWeight = truck.capacity;
    unsigned long long maxValue = 0;

    bool foundSol = false;

	static unsigned int minItems = n + 1;

    while (true) {
        unsigned long long totalValue = 0;
        unsigned long long totalWeight = 0;

        for (unsigned int k = 0; k < n; k++) {
            if (curCandidate[k]) {
                totalValue += values[k];
                totalWeight += weights[k];
            }
        }

        if (totalWeight <= maxWeight) {
            unsigned int currentCount = 0;
            for (unsigned int k = 0; k < n; ++k) {
                if (curCandidate[k]) currentCount++;
            }

            if (!foundSol || totalValue > maxValue || (totalValue == maxValue && currentCount < minItems)) {
                foundSol = true;
                maxValue = totalValue;
                minItems = currentCount;
                for (unsigned int k = 0; k < n; ++k) {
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

Solution runBruteForceBacktracking(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "\nRunning Brute-Force with Backtracking...\n";

    const unsigned int n = pallets.size();
    std::vector<unsigned long long> values(n);
    std::vector<unsigned int> weights(n);
    std::vector<bool> usedItems(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

    std::vector<bool> curItems(n, false);

    unsigned long long maxValue = 0;
    unsigned int minItems = n + 1;

    std::function<void(unsigned int, unsigned int, unsigned long long, unsigned int)> knapsackBTRec;
    knapsackBTRec = [&](unsigned int curIndex, unsigned int remainingWeight, unsigned long long curValue, unsigned int curCount) {
        if (curIndex == n) {
            if (curValue > maxValue || (curValue == maxValue && curCount < minItems)) {
                maxValue = curValue;
                minItems = curCount;
                usedItems = curItems;
            }
            return;
        }

        if (weights[curIndex] <= remainingWeight) {
            curItems[curIndex] = true;
            knapsackBTRec(curIndex + 1, remainingWeight - weights[curIndex], curValue + values[curIndex], curCount + 1);
            curItems[curIndex] = false;
        }

        knapsackBTRec(curIndex + 1, remainingWeight, curValue, curCount);
    };

    knapsackBTRec(0, truck.capacity, 0, 0);

    Solution sol;
    sol.totalProfit = maxValue;
    for (unsigned int i = 0; i < n; ++i) {
        if (usedItems[i]) {
            sol.pallets.push_back(pallets[i].id);
        }
    }

    return sol;
}


Solution runDynamicProgramming(const Truck& truck, const std::vector<Pallet>& pallets) {
    const unsigned int n = pallets.size();
    std::vector<unsigned int> values(n), weights(n);
    std::vector<bool> usedItems(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

    unsigned int maxProfit = knapsackDP(values, weights, n, truck.capacity, usedItems);

    Solution sol;
    sol.totalProfit = maxProfit;
    for (unsigned int i = 0; i < n; ++i) {
        if (usedItems[i]) {
            sol.pallets.push_back(pallets[i].id);
        }
    }

    return sol;
}


unsigned int knapsackDP(const std::vector<unsigned int>& values, const std::vector<unsigned int>& weights,
                        unsigned int n, unsigned int maxWeight, std::vector<bool>& usedItems) {
    std::vector<std::vector<unsigned int>> maxValue(n, std::vector<unsigned int>(maxWeight + 1, 0));

    for (unsigned int k = 0; k <= maxWeight; ++k) {
        maxValue[0][k] = (k >= weights[0]) ? values[0] : 0;
    }

    for (unsigned int i = 1; i < n; ++i) {
        for (unsigned int k = 1; k <= maxWeight; ++k) {
            if (k < weights[i]) {
                maxValue[i][k] = maxValue[i - 1][k];
            } else {
                maxValue[i][k] = std::max(
                    maxValue[i - 1][k],
                    maxValue[i - 1][k - weights[i]] + values[i]
                );
            }
        }
    }

    usedItems.assign(n, false);
    unsigned int remainingWeight = maxWeight;

    for (int i = n - 1; i > 0; --i) {
        if (maxValue[i][remainingWeight] != maxValue[i - 1][remainingWeight]) {
            usedItems[i] = true;
            remainingWeight -= weights[i];
        }
    }
    if (remainingWeight >= weights[0] && maxValue[0][remainingWeight] != 0)
        usedItems[0] = true;

    /*
    unsigned int totalWeight = 0;
    for (unsigned int i = 0; i < n; ++i)
        if (usedItems[i]) totalWeight += weights[i];
    std::cout << "Total selected weight: " << totalWeight << "\n";
    */
    return maxValue[n - 1][maxWeight];
}

Solution runGreedy(const Truck& truck, const std::vector<Pallet>& pallets) {
    const unsigned int n = pallets.size();
    std::vector<unsigned int> values(n), weights(n);
    std::vector<bool> usedItems(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
    }

    unsigned int profit = knapsackGreedy(values, weights, n, truck.capacity, usedItems);

    Solution sol;
    sol.totalProfit = profit;
    for (unsigned int i = 0; i < n; ++i) {
        if (usedItems[i]) sol.pallets.push_back(pallets[i].id);
    }

    return sol;
}


unsigned int knapsackGreedy(const std::vector<unsigned int>& values,
                            const std::vector<unsigned int>& weights,
                            unsigned int n, unsigned int maxWeight,
                            std::vector<bool>& usedItems) {
    std::vector<unsigned int> P(n);
    for (unsigned int i = 0; i < n; ++i) P[i] = i;

    std::sort(P.begin(), P.end(), [&](unsigned int i, unsigned int j) {
        double r1 = static_cast<double>(values[i]) / weights[i];
        double r2 = static_cast<double>(values[j]) / weights[j];
        return r1 > r2;
    });

    usedItems.assign(n, false);
    unsigned int totalWeight = 0, totalProfit = 0;

    for (unsigned int i = 0; i < n; ++i) {
        unsigned int idx = P[i];
        if (totalWeight + weights[idx] <= maxWeight) {
            usedItems[idx] = true;
            totalWeight += weights[idx];
            totalProfit += values[idx];
        }
    }

    return totalProfit;
}



// Placeholder for ILP (or other advanced method)
Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "Running ILP algorithm...\n";
    // TODO: Implement ILP formulation/solver
    return {};
}
