#include "Menu.h"
#include "Algorithms.h"
#include <iostream>

using namespace std;

void Menu::displayMainMenu() {
    int option;

    while (true) {
        cout << "\n==== Pallet Packing Optimization Tool ====\n";
        cout << "1. Load Dataset\n";
        cout << "2. Select Algorithm\n";
        cout << "3. Run Algorithm\n";
        cout << "0. Exit\n";
        cout << "Select an option: ";
        cin >> option;

        switch (option) {
            case 1: loadDataset(); break;
            case 2: selectAlgorithm(); break;
            case 3: runAlgorithm(); break;
            case 0: cout << "Exiting...\n"; return;
            default: cout << "Invalid option.\n";
        }
    }
}

void Menu::loadDataset() {
    cout << "Enter dataset ID: ";
    cin >> datasetId;
    if (stoi(datasetId) < 10) datasetId = '0' + datasetId;
    if (parseDataset(datasetId, truck, pallets)) {
        cout << "\n Dataset loaded successfully.\n";
    } else {
        cout << "\n Failed to load dataset.\n";
    }
}

void Menu::selectAlgorithm() {
    cout << "\n==== Choose Algorithm ====\n";
    cout << "1. Exhaustive (Brute-Force)\n";
    cout << "2. Dynamic Programming\n";
    cout << "3. Approximation (Greedy)\n";
    cout << "4. Integer Linear Programming\n";
    cout << "0. Cancel\n";
    cout << "Select an option: ";

    cin >> algorithmChoice;

    if (algorithmChoice > 0 && algorithmChoice <= 4) {
        cout << "\n Algorithm selected successfully.\n";
    } else {
        cout << "\n Failed to select an algorithm.\n";
    }

}

void Menu::runAlgorithm() {
    string x;
    if (algorithmChoice == -1) {
        cout << "Please select an algorithm first.\n";
        return;
    }
    if (pallets.empty()) {
        cout << "Please load a dataset first.\n";
        return;
    }

    switch (algorithmChoice) {
        case 1:
            int bruteForceOption;
            cout << "\n==== Classic Brute-Force or with BackTracking? ====\n";
            cout << "1. Classic\n";
            cout << "2. With BackTracking\n";
            cout << "Select an option: ";
            cin >> bruteForceOption;
            if (bruteForceOption == 1) {result = runBruteForce(truck, pallets); break;}
            result = runBruteForceBacktracking(truck, pallets); break;


        case 2: result = runDynamicProgramming(truck, pallets); break;
        case 3: result = runGreedy(truck, pallets); break;
        case 4: result = runILP(truck, pallets); break;
        default: cout << "Invalid algorithm.\n";
    }

    if (!result.pallets.empty()) {
        cout << "Total Profit: " << result.totalProfit << "\n";
        cout << "Selected Pallets: ";
        for (int pallet : result.pallets) cout << pallet << " ";
        cout << "\n";
    } else {
        cout << "No results to display.\n";
    }

    cout << "Press any key to continue: ";
    cin >> x;
}