#include "Menu.h"
#include "Algorithms.h"
#include "PerformanceEvaluator.h"
#include <iostream>
#include <limits>

using namespace std;

/**
 * @brief Displays the main menu and handles user input for selecting options.
 *
 * Loops until the user chooses to exit. Offers options to load dataset,
 * select an algorithm, and run the algorithm.
 *
 * @complexity O(1) per user input; total depends on interaction loop.
 */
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

/**
 * @brief Loads a dataset based on user input.
 *
 * Allows the user to choose between a predefined dataset or provide custom paths.
 * Parses the corresponding truck and pallet data.
 *
 * @return True if loading was successful, false otherwise.
 *
 * @complexity O(n), where n is the number of pallets loaded.
 */
bool Menu::loadDataset() {
    std::string choice;
    std::cout << "\n====Select dataset option====\n";
    std::cout << "1. Predefined dataset\n";
    std::cout << "2. Custom dataset\n";
    std::cout << "Enter choice (1-2): ";
    std::getline(std::cin >> std::ws, choice);

    std::string truckFilePath, palletsFilePath;

    if (choice == "1") {
        std::cout << "\nEnter dataset ID: ";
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
        std::string basePath = "../data/" + customFolder + "/";

        std::string truckFileName, palletsFileName;
        std::cout << "Enter truck file name (e.g., Truck.csv): ";
        std::getline(std::cin >> std::ws, truckFileName);
        std::cout << "Enter pallets file name (e.g., Pallets.csv): ";
        std::getline(std::cin >> std::ws, palletsFileName);

        truckFilePath = basePath + truckFileName;
        palletsFilePath = basePath + palletsFileName;

		std::cout << "Truck file path: " << truckFilePath << std::endl;
		std::cout << "Pallets file path: " << palletsFilePath << std::endl;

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

/**
 * @brief Prompts the user to choose which algorithm to use.
 *
 * Stores the selection internally for later use.
 *
 * @complexity O(1)
 */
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

/**
 * @brief Runs the previously selected algorithm.
 *
 * If performance evaluation is enabled, it runs with evaluation.
 * Otherwise, it runs the algorithm directly.
 *
 * @complexity Depends on the chosen algorithm:
 * - Brute-force: O(2^n)
 * - Dynamic Programming: O(n * W)
 * - Greedy: O(n log n)
 * - ILP: Exponential
 */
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

/**
 * @brief Executes the selected algorithm and prints the result.
 *
 * Designed for simple runs without benchmarking or evaluation.
 *
 * @complexity Same as `runAlgorithm()`, based on algorithm chosen.
 */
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

    std::cout << "Press Enter to continue: ";
    std::cin.get();
}

/**
 * @brief Executes the selected algorithm and evaluates its performance.
 *
 * Calls PerformanceEvaluator to benchmark execution time and solution quality.
 *
 * @complexity Same as `runAlgorithm()`, plus O(1) evaluation overhead.
 */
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

    std::cout << "Press Enter to continue...";
    std::cin.get();
}
