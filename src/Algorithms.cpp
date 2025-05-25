//
// Created by xaninhozzz on 5/22/25.
//

#include "Algorithms.h"
#include <iostream>
#include <functional>
#include <climits>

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

	/*
	for (unsigned int i = 0; i < n; ++i) {
    std::cout << "Pallet ID: " << pallets[i].id
              << " Weight: " << pallets[i].weight
              << " Profit: " << pallets[i].profit << "\n";
	}
	*/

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

            static unsigned int minPalletID = UINT_MAX; // initialize somewhere before loop

if (!foundSol ||
    totalValue > maxValue ||
    (totalValue == maxValue && currentCount < minItems) ||
    (totalValue == maxValue && currentCount == minItems /* current candidate's min pallet ID < minPalletID */))
{
    // Find min pallet id in current candidate
    unsigned int curMinID = UINT_MAX;
    for (unsigned int k = 0; k < n; ++k) {
        if (curCandidate[k] && pallets[k].id < curMinID) {
            curMinID = pallets[k].id;
        }
    }

    if (!foundSol || totalValue > maxValue || currentCount < minItems || curMinID < minPalletID) {
        foundSol = true;
        maxValue = totalValue;
        minItems = currentCount;
        minPalletID = curMinID;
        for (unsigned int k = 0; k < n; ++k) {
            usedItems[k] = curCandidate[k];
        }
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

    unsigned int minPalletID = UINT_MAX; // declare before recursion starts

std::function<void(unsigned int, unsigned int, unsigned long long, unsigned int)> knapsackBTRec;
knapsackBTRec = [&](unsigned int curIndex, unsigned int remainingWeight, unsigned long long curValue, unsigned int curCount) {
    if (curIndex == n) {
        if (curValue > maxValue ||
            (curValue == maxValue && curCount < minItems) ||
            (curValue == maxValue && curCount == minItems)) {

            unsigned int curMinID = UINT_MAX;
            for (unsigned int i = 0; i < n; ++i) {
                if (curItems[i] && pallets[i].id < curMinID) {
                    curMinID = pallets[i].id;
                }
            }

            if (curValue > maxValue ||
                curCount < minItems ||
                (curCount == minItems && curMinID < minPalletID)) {

                maxValue = curValue;
                minItems = curCount;
                minPalletID = curMinID;
                usedItems = curItems;
            }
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
    std::vector<unsigned int> values(n), weights(n), palletIDs(n);
    std::vector<bool> usedItems(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        values[i] = pallets[i].profit;
        weights[i] = pallets[i].weight;
        palletIDs[i] = pallets[i].id;  // <-- add this
    }

    unsigned int maxProfit = knapsackDP(values, weights, palletIDs, n, truck.capacity, usedItems);

    Solution sol;
    sol.totalProfit = maxProfit;
    for (unsigned int i = 0; i < n; ++i) {
        if (usedItems[i]) {
            sol.pallets.push_back(pallets[i].id);
        }
    }

    return sol;
}



unsigned int knapsackDP(const std::vector<unsigned int>& values,
                       const std::vector<unsigned int>& weights,
                       const std::vector<unsigned int>& palletIDs,
                       unsigned int n, unsigned int maxWeight,
                       std::vector<bool>& usedItems) {

    // Separate DP tables
    std::vector<std::vector<unsigned int>> dpProfit(n, std::vector<unsigned int>(maxWeight + 1, 0));
    std::vector<std::vector<unsigned int>> dpCount(n, std::vector<unsigned int>(maxWeight + 1, 0));
    std::vector<std::vector<unsigned int>> dpMinID(n, std::vector<unsigned int>(maxWeight + 1, UINT_MAX));

    // Initialize for i = 0
    for (unsigned int k = 0; k <= maxWeight; ++k) {
        if (k >= weights[0]) {
            dpProfit[0][k] = values[0];
            dpCount[0][k] = 1;
            dpMinID[0][k] = palletIDs[0];
        }
    }

    // Fill DP table
    for (unsigned int i = 1; i < n; ++i) {
        for (unsigned int k = 0; k <= maxWeight; ++k) {
            // Option 1: don't take item i
            unsigned int profit1 = dpProfit[i - 1][k];
            unsigned int count1 = dpCount[i - 1][k];
            unsigned int minID1 = dpMinID[i - 1][k];

            // Option 2: take item i (if fits)
            unsigned int profit2 = 0, count2 = 0;
            unsigned int minID2 = UINT_MAX;
            if (k >= weights[i]) {
                profit2 = dpProfit[i - 1][k - weights[i]] + values[i];
                count2 = dpCount[i - 1][k - weights[i]] + 1;
                minID2 = std::min(dpMinID[i - 1][k - weights[i]], palletIDs[i]);
            }

            // Choose better option with tie-breaks
            if (profit2 > profit1 ||
               (profit2 == profit1 && count2 < count1) ||
               (profit2 == profit1 && count2 == count1 && minID2 < minID1)) {
                dpProfit[i][k] = profit2;
                dpCount[i][k] = count2;
                dpMinID[i][k] = minID2;
            } else {
                dpProfit[i][k] = profit1;
                dpCount[i][k] = count1;
                dpMinID[i][k] = minID1;
            }
        }
    }

    // Backtracking
    usedItems.assign(n, false);
    unsigned int remainingWeight = maxWeight;
    for (int i = n - 1; i > 0; --i) {
        if (dpProfit[i][remainingWeight] != dpProfit[i - 1][remainingWeight] ||
            dpCount[i][remainingWeight] != dpCount[i - 1][remainingWeight] ||
            dpMinID[i][remainingWeight] != dpMinID[i - 1][remainingWeight]) {
            usedItems[i] = true;
            remainingWeight -= weights[i];
        }
    }
    if (remainingWeight >= weights[0] && dpProfit[0][remainingWeight] != 0)
        usedItems[0] = true;

    return dpProfit[n - 1][maxWeight];
}


/*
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
        if (r1 == r2) {
            return weights[i] < weights[j];  // tie-breaker: prefer lighter pallet
        }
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
*/

unsigned int knapsackGreedy(const std::vector<unsigned int>& values,
                            const std::vector<unsigned int>& weights,
                            unsigned int n, unsigned int maxWeight,
                            std::vector<bool>& usedItems) {

    std::vector<unsigned int> P(n);
    for (unsigned int i = 0; i < n; ++i) P[i] = i;

    // Sort by ratio descending, tie-break heavier pallet first, then smaller pallet ID
    std::sort(P.begin(), P.end(), [&](unsigned int i, unsigned int j) {
        double r1 = static_cast<double>(values[i]) / weights[i];
        double r2 = static_cast<double>(values[j]) / weights[j];
        if (r1 != r2) return r1 > r2;
        if (weights[i] != weights[j]) return weights[i] > weights[j];
        return i < j;  // smaller pallet ID last tie-break
    });

	std::cout << "\nSorted pallets order by index (ID): ";
	for (auto idx : P) {
    	std::cout << (idx + 1) << " ";  // assuming pallet ID = idx + 1
	}
	std::cout << std::endl;

    usedItems.assign(n, false);
    std::vector<bool> currentUsed(n, false);

    unsigned int totalWeight = 0, totalProfit = 0;
    unsigned int maxProfit = 0;
    unsigned int minCount = n + 1;
    std::vector<unsigned int> bestPalletIDs;
    std::vector<bool> bestUsedItems(n, false);

    for (unsigned int i = 0; i < n; ++i) {
        unsigned int idx = P[i];
        if (totalWeight + weights[idx] <= maxWeight) {
            currentUsed[idx] = true;
            totalWeight += weights[idx];
            totalProfit += values[idx];

            // Build current pallet IDs (+1 for real IDs starting at 1)
            std::vector<unsigned int> currentPalletIDs;
            for (unsigned int j = 0; j < n; ++j) {
                if (currentUsed[j]) currentPalletIDs.push_back(j + 1);
            }
            std::sort(currentPalletIDs.begin(), currentPalletIDs.end());

            unsigned int currentCount = currentPalletIDs.size();

            bool updateBest = false;

            if (totalProfit > maxProfit) {
                updateBest = true;
            } else if (totalProfit == maxProfit) {
                if (currentCount < minCount) {
                    updateBest = true;
                } else if (currentCount == minCount) {
                    std::vector<unsigned int> sortedBest = bestPalletIDs;
                    std::sort(sortedBest.begin(), sortedBest.end());
                    if (std::lexicographical_compare(
                            currentPalletIDs.begin(), currentPalletIDs.end(),
                            sortedBest.begin(), sortedBest.end())) {
                        updateBest = true;
                    }
                }
            }

            if (updateBest) {
                maxProfit = totalProfit;
                minCount = currentCount;
                bestPalletIDs = currentPalletIDs;
                bestUsedItems = currentUsed;
            }
        }
    }

    usedItems = bestUsedItems;
    return maxProfit;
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





// Placeholder for ILP (or other advanced method)
Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets) {
    std::cout << "Running ILP algorithm...\n";
    // TODO: Implement ILP formulation/solver
    return {};
}
