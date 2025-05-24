//
// Created by xaninhozzz on 5/22/25.
//

#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Data.h"

Solution runBruteForce(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runBruteForceBacktracking(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runDynamicProgramming(const Truck& truck, const std::vector<Pallet>& pallets);
unsigned int knapsackDP(const std::vector<unsigned int>& values,
                        const std::vector<unsigned int>& weights,
						const std::vector<unsigned int>& palletIDs,
                        unsigned int n, unsigned int maxWeight,
                        std::vector<bool>& usedItems);
Solution runGreedy(const Truck& truck, const std::vector<Pallet>& pallets);
unsigned int knapsackGreedy(const std::vector<unsigned int>& values,
                            const std::vector<unsigned int>& weights,
                            unsigned int n, unsigned int maxWeight,
                            std::vector<bool>& usedItems);
Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets);

#endif // ALGORITHMS_H
