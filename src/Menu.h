#ifndef MENU_H
#define MENU_H

#include "Data.h"

class Menu {
private:
    int algorithmChoice = -1;
    std::string datasetId;
    Truck truck;
    std::vector<Pallet> pallets;
    Solution result;

    bool loadDataset();
    void selectAlgorithm();
    void runAlgorithm();

public:
    void displayMainMenu();
};

#endif // MENU_H
