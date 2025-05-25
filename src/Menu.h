#ifndef MENU_H
#define MENU_H

#include "Data.h"

/**
 * @brief Handles the user interface and coordinates dataset loading and algorithm execution.
 */
class Menu {
private:
    int algorithmChoice = -1;
    std::string datasetId;
	std::string currentDatasetName;
    Truck truck;
    std::vector<Pallet> pallets;
    Solution result;

	/**
     * @brief Prompts the user to load a dataset (predefined or custom).
     *
     * @return True if dataset was loaded successfully, false otherwise.
     *
     * @complexity O(n), where n is the number of lines/items in the dataset files.
     */
    bool loadDataset();

	/**
     * @brief Prompts the user to choose an algorithm.
     *
     * @complexity O(1)
     */
    void selectAlgorithm();

	/**
     * @brief Runs the selected algorithm on the current dataset.
     *
     * @complexity Depends on the selected algorithm.
     */
	void runAlgorithm();

	/**
     * @brief Runs the selected algorithm directly (without evaluation).
     *
     * @complexity Depends on the selected algorithm.
     */
    void runAlgorithmDirect();

	/**
     * @brief Runs the selected algorithm and evaluates its performance.
     *
     * @complexity Depends on the selected algorithm + evaluation overhead.
     */
	void runAlgorithmWithEvaluation();


public:
	/**
     * @brief Displays the main menu and handles user input.
     *
     * @complexity O(1) per interaction; loops until user exits.
     */
    void displayMainMenu();
};

#endif // MENU_H
