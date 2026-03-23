#ifndef MENU_H
#define MENU_H

#include "graph.h"
#include "algorithms.h"
#include <string>

class Menu {
public:
    static void displayMainMenu();
    static void displayAlgorithmMenu();
    static void runInteractiveMode();

private:
    static Graph* currentGraph;

    static void inputGraph();
    static void loadGraphFromFile();
    static void saveGraphToFile();
    static void displayGraphInfo();
    static void runAlgorithm(int choice);
    static void runDijkstra();
    static void runBFS();
    static void runDFS();
    static void runConnectivity();
    static void runMST();
    static void runSCC();
    static void runColoring();
    static void compareAlgorithms();
    static void exportGraphVisualization();
};

#endif // MENU_H
