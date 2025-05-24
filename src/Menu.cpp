#include "Menu.h"
#include "Algorithms.h"
#include "PerformanceEvaluator.h"
#include <iostream>
#include <limits>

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

bool Menu::loadDataset() {
    std::string choice;
    std::cout << "Select dataset option:\n";
    std::cout << "1. Predefined dataset\n";
    std::cout << "2. Custom dataset\n";
    std::cout << "Enter choice (1-2): ";
    std::getline(std::cin >> std::ws, choice);

    std::string truckFilePath, palletsFilePath;

    if (choice == "1") {
        std::cout << "Enter dataset ID (e.g., 01, 05, 10): ";
        std::getline(std::cin >> std::ws, datasetId);

        int idNum = std::stoi(datasetId);
        if (idNum < 10 && datasetId.size() == 1)
            datasetId = "0" + datasetId;

        std::string basePath = (idNum >= 1 && idNum <= 4) ? "../data/datasets/" : "../data/datasets-extra/";

        truckFilePath = basePath + "TruckAndPallets_" + datasetId + ".csv";
        palletsFilePath = basePath + "Pallets_" + datasetId + ".csv";

		currentDatasetName = "Pallets_" + datasetId;
    } else if (choice == "2") {
        std::string customFolder;
        std::cout << "Enter custom folder inside data/: ";
        std::getline(std::cin >> std::ws, customFolder);
        std::string basePath = "data/" + customFolder + "/";

        std::string truckFileName, palletsFileName;
        std::cout << "Enter truck file name (e.g., Truck.csv): ";
        std::getline(std::cin >> std::ws, truckFileName);
        std::cout << "Enter pallets file name (e.g., Pallets.csv): ";
        std::getline(std::cin >> std::ws, palletsFileName);

        truckFilePath = basePath + truckFileName;
        palletsFilePath = basePath + palletsFileName;

		currentDatasetName = palletsFileName;
    } else {
        std::cout << "Invalid choice.\n";
        return false;
    }

    bool success = parseDataset(truckFilePath, palletsFilePath, truck, pallets);
    if (success) {
        std::cout << "\nDataset loaded successfully.\n";
    } else {
        std::cout << "\nFailed to load dataset.\n";
    }
    return success;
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

    if (algorithmChoice == 1 && pallets.size() > 20) {
        char proceed;
        while (true) {
            cout << "\nWarning: Brute-force (Classic or Backtracking) is not recommended for more than 20 pallets (current: "
                 << pallets.size() << ").\n";
            cout << "It may take a very long time to complete.\n";
            cout << "Do you want to proceed anyway? (y/n): ";
            cin >> proceed;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (proceed == 'y' || proceed == 'Y') break;
            else if (proceed == 'n' || proceed == 'N') {
                cout << "Algorithm selection canceled.\n";
                algorithmChoice = -1;
                return;
            } else {
                cout << "Invalid input. Please type 'y' or 'n'.\n";
            }
        }
    }


    if (algorithmChoice > 0 && algorithmChoice <= 4) {
        cout << "\n Algorithm selected successfully.\n";
    } else {
        cout << "\n Failed to select an algorithm.\n";
    }

}

void Menu::runAlgorithm() {
    if (algorithmChoice == -1) {
        std::cout << "Please select an algorithm first.\n";
        return;
    }
    if (pallets.empty()) {
        std::cout << "Please load a dataset first.\n";
        return;
    }

    char evalChoice;
    std::cout << "Run with performance evaluation? (y/n): ";
    std::cin >> evalChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear newline

    if (evalChoice == 'y' || evalChoice == 'Y') {
        runAlgorithmWithEvaluation();
    } else {
        runAlgorithmDirect();
    }
}

void Menu::runAlgorithmDirect() {
    Solution result;

    switch (algorithmChoice) {
        case 1: {
            int bruteForceOption;
            std::cout << "\n==== Classic Brute-Force or with BackTracking? ====\n";
            std::cout << "1. Classic\n2. With BackTracking\nSelect an option: ";
            std::cin >> bruteForceOption;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (bruteForceOption == 1)
                result = runBruteForce(truck, pallets);
            else
                result = runBruteForceBacktracking(truck, pallets);
            break;
        }
        case 2:
            result = runDynamicProgramming(truck, pallets);
            break;
        case 3:
            result = runGreedy(truck, pallets);
            break;
        case 4:
            result = runILP(truck, pallets);
            break;
        default:
            std::cout << "Invalid algorithm.\n";
            return;
    }

    if (!result.pallets.empty()) {
        std::cout << "Total Profit: " << result.totalProfit << "\n";
        std::cout << "Selected Pallets: ";
        for (int pallet : result.pallets) std::cout << pallet << " ";
        std::cout << "\n";
    } else {
        std::cout << "No results to display.\n";
    }

    std::cout << "Press any key to continue: ";
    std::cin.get();
}


void Menu::runAlgorithmWithEvaluation() {
    PerformanceResult perfResult;

    switch (algorithmChoice) {
        case 1: {
            int bfOption;
            std::cout << "\nClassic (1) or Backtracking (2)? ";
            std::cin >> bfOption;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (bfOption == 1)
                perfResult = timeAndLogAlgorithm("BruteForce", currentDatasetName, runBruteForce, truck, pallets);
            else
                perfResult = timeAndLogAlgorithm("BruteForceBacktracking", currentDatasetName, runBruteForceBacktracking, truck, pallets);
            break;
        }
        case 2:
            perfResult = timeAndLogAlgorithm("DynamicProgramming", currentDatasetName, runDynamicProgramming, truck, pallets);
            break;
        case 3:
            perfResult = timeAndLogAlgorithm("Greedy", currentDatasetName, runGreedy, truck, pallets);
            break;
        case 4:
            perfResult = timeAndLogAlgorithm("ILP", currentDatasetName, runILP, truck, pallets);
            break;
        default:
            std::cout << "Invalid algorithm.\n";
            return;
    }

    if (perfResult.palletsCount > 0) {
        std::cout << "Total Profit: " << perfResult.profit << "\n";
        std::cout << "Number of Pallets: " << perfResult.palletsCount << "\n";
        std::cout << "Execution Time (seconds): " << perfResult.executionTime << "\n";
    } else {
        std::cout << "No results to display.\n";
    }

    std::cout << "Press any key to continue...";
    std::cin.get();
}
