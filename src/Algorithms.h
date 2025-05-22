//
// Created by xaninhozzz on 5/22/25.
//

#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Data.h"

Solution runBruteForce(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runBruteForceBacktracking(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runDynamicProgramming(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runGreedy(const Truck& truck, const std::vector<Pallet>& pallets);
Solution runILP(const Truck& truck, const std::vector<Pallet>& pallets);

#endif // ALGORITHMS_H
