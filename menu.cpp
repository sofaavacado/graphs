#include "menu.h"
#include "tests.h"
#include <Windows.h>
#include <iostream>
#include <iomanip>
#include <fstream>  
#include <vector>

Graph* Menu::currentGraph = nullptr;

void Menu::displayMainMenu() {
    std::cout << "\n+-------------------------------------------------------+\n";
    std::cout << "|    ЛАБОРАТОРНАЯ РАБОТА №3 - АЛГОРИТМЫ НА ГРАФАХ      |\n";
    std::cout << "+-------------------------------------------------------+\n";
    std::cout << "|  1. Построить граф (ручной ввод)                      |\n";
    std::cout << "|  2. Загрузить граф из файла                           |\n";
    std::cout << "|  3. Вывести информацию о графе                        |\n";
    std::cout << "|  4. Выполнить алгоритм                                |\n";
    std::cout << "|  5. Сравнить алгоритмы                                |\n";
    std::cout << "|  6. Сохранить граф в файл                             |\n";
    std::cout << "|  7. Запустить тесты                                   |\n";
    std::cout << "|  8. Экспортировать визуализацию                       |\n";
    std::cout << "|  0. Выход                                             |\n";
    std::cout << "+-------------------------------------------------------+\n";
}

void Menu::displayAlgorithmMenu() {
    std::cout << "\n+-------------------------------+\n";
    std::cout << "|   Выберите алгоритм:          |\n";
    std::cout << "+-------------------------------+\n";
    std::cout << "|  1. Дейкстра (кратч. пути)   |\n";
    std::cout << "|  2. BFS (поиск в ширину)     |\n";
    std::cout << "|  3. DFS (поиск в глубину)    |\n";
    std::cout << "|  4. Компоненты связности     |\n";
    std::cout << "|  5. MST (Kruskal)            |\n";
    std::cout << "|  6. Сильная связность (SCC)  |\n";
    std::cout << "|  7. Раскраска графа          |\n";
    std::cout << "+-------------------------------+\n";
}

void Menu::inputGraph() {
    std::cout << "\n=== Построение графа ===\n";

    int type;
    std::cout << "Выберите тип графа:\n";
    std::cout << "  1. Ориентированный\n";
    std::cout << "  2. Неориентированный\n";
    std::cout << "Выбор: ";
    std::cin >> type;

    if (currentGraph) delete currentGraph;
    currentGraph = new Graph(type == 1);

    std::cout << "\nВводите рёбра в формате: V1 V2 [вес]\n";
    std::cout << "Для завершения введите 'exit'\n\n";

    std::string v1, v2;
    double weight;

    while (true) {
        std::cout << "Ребро: ";
        std::cin >> v1;

        if (v1 == "exit") break;

        std::cin >> v2;

        if (std::cin >> weight) {
            currentGraph->addEdge(v1, v2, weight);
        }
        else {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            currentGraph->addEdge(v1, v2, 1.0);
        }
    }

    std::cout << "\nГраф построен успешно!\n";
}

void Menu::loadGraphFromFile() {
    std::string filename;
    std::cout << "\nВведите имя файла: ";
    std::cin >> filename;

    try {
        if (currentGraph) delete currentGraph;
        currentGraph = new Graph(Graph::loadFromFile(filename));
        std::cout << "Граф загружен успешно!\n";
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void Menu::saveGraphToFile() {
    if (!currentGraph) {
        std::cout << "Сначала постройте или загрузите граф!\n";
        return;
    }

    std::string filename;
    std::cout << "\nВведите имя файла для сохранения: ";
    std::cin >> filename;

    try {
        currentGraph->saveToFile(filename);
        std::cout << "Граф сохранён успешно!\n";
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void Menu::displayGraphInfo() {
    if (!currentGraph) {
        std::cout << "Сначала постройте или загрузите граф!\n";
        return;
    }

    currentGraph->print();
}

void Menu::exportGraphVisualization() {
    if (!currentGraph) {
        std::cout << "Сначала постройте или загрузите граф!\n";
        return;
    }

    std::cout << "\n=== Экспорт визуализации ===\n";
    std::cout << "Введите имя файла (например, my_graph): ";

    std::string filename;
    std::cin >> filename;

    if (filename.find(".txt") == std::string::npos) {
        filename += ".txt";
    }

    try {
        currentGraph->saveToFile(filename);

        std::cout << "\n? Граф экспортирован: " << filename << "\n";
        std::cout << "Запуск визуализации...\n";

        // Пробуем разные варианты команды Python
        std::string pngFile = filename.substr(0, filename.find(".txt")) + ".png";
        std::string commands[] = {
            "py visualize_graph.py " + filename + " " + pngFile,
            "python visualize_graph.py " + filename + " " + pngFile,
            "python3 visualize_graph.py " + filename + " " + pngFile
        };

        bool success = false;
        for (const auto& cmd : commands) {
            int result = system(cmd.c_str());
            if (result == 0) {
                success = true;
                std::cout << "? Визуализация создана: " << pngFile << "\n";
                std::cout << "? Изображение открыто!\n";
                break;
            }
        }

        if (!success) {
            std::cout << "? Python не найден или visualize_graph.py отсутствует\n";
            std::cout << "  Установите Python и создайте visualize_graph.py в той же папке\n";
        }

    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}


void Menu::runDijkstra() {
    std::string source, target;
    std::cout << "Введите начальную вершину: ";
    std::cin >> source;
    std::cout << "Введите целевую вершину (для вывода пути): ";
    std::cin >> target;

    DijkstraResult result = GraphAlgorithms::dijkstra(*currentGraph, source);

    std::cout << "\n=== Результаты алгоритма Дейкстры ===\n";
    std::cout << "Расстояния:\n";
    for (const auto& pair : result.distances) {
        std::cout << "  " << pair.first << ": ";
        if (pair.second == std::numeric_limits<double>::infinity()) {
            std::cout << "?\n";
        }
        else {
            std::cout << pair.second << "\n";
        }
    }

    std::vector<std::string> path;
    if (result.distances.find(target) != result.distances.end()) {
        std::cout << "\nПуть от " << source << " до " << target << ":\n";
        std::string current = target;

        while (!current.empty()) {
            path.insert(path.begin(), current);
            auto it = result.previous.find(current);
            if (it != result.previous.end()) {
                current = it->second;
            }
            else {
                break;
            }
        }

        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " -> ";
        }
        std::cout << "\n";
    }

    std::cout << "Время выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";

    // НОВОЕ: Предложение визуализировать путь
    if (!path.empty() && path.size() > 1) {
        std::cout << "\nВизуализировать этот путь на графе? (y/n): ";
        char answer;
        std::cin >> answer;

        if (answer == 'y' || answer == 'Y') {
            // Сохраняем граф
            std::string graphFile = "dijkstra_graph.txt";
            currentGraph->saveToFile(graphFile);

            // Сохраняем путь
            std::string pathFile = "dijkstra_path.txt";
            std::ofstream pf(pathFile);
            for (size_t i = 0; i < path.size(); ++i) {
                pf << path[i];
                if (i < path.size() - 1) pf << " -> ";
            }
            pf.close();

            std::cout << "\nЗапуск визуализации...\n";

            // Пробуем запустить Python
            std::string commands[] = {
                "py visualize_graph.py " + graphFile + " dijkstra_result.png " + pathFile,
                "python visualize_graph.py " + graphFile + " dijkstra_result.png " + pathFile,
                "python3 visualize_graph.py " + graphFile + " dijkstra_result.png " + pathFile
            };

            bool success = false;
            for (const auto& cmd : commands) {
                int res = system(cmd.c_str());
                if (res == 0) {
                    success = true;
                    std::cout << "? Визуализация создана: dijkstra_result.png\n";
                    break;
                }
            }

            if (!success) {
                std::cout << "? Ошибка визуализации\n";
                std::cout << "  Выполните вручную:\n";
                std::cout << "  py visualize_graph.py " << graphFile << " dijkstra_result.png " << pathFile << "\n";
            }
        }
    }
}

void Menu::runBFS() {
    std::string source;
    std::cout << "Введите начальную вершину: ";
    std::cin >> source;

    TraversalResult result = GraphAlgorithms::bfs(*currentGraph, source);

    std::cout << "\n=== Результаты BFS ===\n";
    std::cout << "Порядок обхода: ";
    for (const auto& v : result.order) {
        std::cout << v << " ";
    }
    std::cout << "\n";
    std::cout << "Посещено вершин: " << result.visited.size() << "\n";
    std::cout << "Время выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";
}

void Menu::runDFS() {
    std::string source;
    std::cout << "Введите начальную вершину: ";
    std::cin >> source;

    TraversalResult result = GraphAlgorithms::dfs(*currentGraph, source);

    std::cout << "\n=== Результаты DFS ===\n";
    std::cout << "Порядок обхода: ";
    for (const auto& v : result.order) {
        std::cout << v << " ";
    }
    std::cout << "\n";
    std::cout << "Посещено вершин: " << result.visited.size() << "\n";
    std::cout << "Время выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";
}

void Menu::runConnectivity() {
    ComponentsResult result = GraphAlgorithms::findConnectivityComponents(*currentGraph);

    std::cout << "\n=== Компоненты связности ===\n";
    std::cout << "Найдено компонент: " << result.components.size() << "\n\n";

    for (size_t i = 0; i < result.components.size(); ++i) {
        std::cout << "Компонента " << (i + 1) << ": ";
        for (const auto& v : result.components[i]) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    }

    std::cout << "\nВремя выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";
}

void Menu::runMST() {
    MSTResult result = GraphAlgorithms::minimumSpanningTree(*currentGraph);

    std::cout << "\n=== Минимальное остовное дерево (Kruskal) ===\n";
    std::cout << "Рёбра остова:\n";

    for (const auto& edge : result.edges) {
        std::cout << "  " << std::get<0>(edge) << " - " << std::get<1>(edge)
            << " (вес: " << std::get<2>(edge) << ")\n";
    }

    std::cout << "\nОбщий вес: " << std::fixed << std::setprecision(2)
        << result.totalWeight << "\n";
    std::cout << "Рёбер в остове: " << result.edges.size() << "\n";
    std::cout << "Время выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";

    // НОВОЕ: Предложение визуализировать MST
    if (!result.edges.empty()) {
        std::cout << "\nВизуализировать минимальное остовное дерево? (y/n): ";
        char answer;
        std::cin >> answer;

        if (answer == 'y' || answer == 'Y') {
            try {
                // Сохраняем граф
                std::string graphFile = "mst_graph.txt";
                currentGraph->saveToFile(graphFile);

                // Сохраняем рёбра MST
                std::string mstFile = "mst_edges.txt";
                std::ofstream mstStream(mstFile);

                if (mstStream.is_open()) {
                    for (const auto& edge : result.edges) {
                        mstStream << std::get<0>(edge) << " "
                            << std::get<1>(edge) << " "
                            << std::get<2>(edge) << "\n";
                    }
                    mstStream.close();

                    std::cout << "\nЗапуск визуализации...\n";

                    // Пробуем запустить Python
                    std::string cmd1 = "py visualize_graph.py " + graphFile + " mst_result.png --mst " + mstFile;
                    std::string cmd2 = "python visualize_graph.py " + graphFile + " mst_result.png --mst " + mstFile;
                    std::string cmd3 = "python3 visualize_graph.py " + graphFile + " mst_result.png --mst " + mstFile;

                    int res = system(cmd1.c_str());
                    if (res != 0) {
                        res = system(cmd2.c_str());
                    }
                    if (res != 0) {
                        res = system(cmd3.c_str());
                    }

                    if (res == 0) {
                        std::cout << "? Визуализация создана: mst_result.png\n";
                    }
                    else {
                        std::cout << "? Ошибка визуализации\n";
                        std::cout << "  Выполните вручную:\n";
                        std::cout << "  py visualize_graph.py " << graphFile << " mst_result.png --mst " << mstFile << "\n";
                    }
                }
                else {
                    std::cout << "Ошибка создания файла рёбер MST\n";
                }

            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
    }
}

void Menu::runSCC() {
    ComponentsResult result = GraphAlgorithms::stronglyConnectedComponents(*currentGraph);

    std::cout << "\n=== Сильно связные компоненты (Kosaraju) ===\n";
    std::cout << "Найдено компонент: " << result.components.size() << "\n\n";

    for (size_t i = 0; i < result.components.size(); ++i) {
        std::cout << "Компонента " << (i + 1) << ": ";
        for (const auto& v : result.components[i]) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    }

    std::cout << "\nВремя выполнения: " << std::fixed << std::setprecision(4)
        << result.executionTime << " мс\n";
}

void Menu::runColoring() {
    auto colors = GraphAlgorithms::graphColoring(*currentGraph);

    std::cout << "\n=== Раскраска графа ===\n";
    for (const auto& pair : colors) {
        std::cout << "  " << pair.first << ": цвет " << pair.second << "\n";
    }
}

void Menu::runAlgorithm(int choice) {
    if (!currentGraph) {
        std::cout << "Сначала постройте или загрузите граф!\n";
        return;
    }

    switch (choice) {
    case 1: runDijkstra(); break;
    case 2: runBFS(); break;
    case 3: runDFS(); break;
    case 4: runConnectivity(); break;
    case 5: runMST(); break;
    case 6: runSCC(); break;
    case 7: runColoring(); break;
    default:
        std::cout << "Неверный выбор!\n";
    }
}

void Menu::compareAlgorithms() {
    if (!currentGraph) {
        std::cout << "Сначала постройте или загрузите граф!\n";
        return;
    }

    std::string source;
    std::cout << "Введите начальную вершину: ";
    std::cin >> source;

    std::cout << "\n=== Сравнение алгоритмов ===\n\n";

    auto dijkstraResult = GraphAlgorithms::dijkstra(*currentGraph, source);
    auto bfsResult = GraphAlgorithms::bfs(*currentGraph, source);
    auto dfsResult = GraphAlgorithms::dfs(*currentGraph, source);

    std::cout << "Алгоритм              | Время (мс)  | Посещено вершин\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << std::left << std::setw(21) << "Дейкстра"
        << "| " << std::setw(10) << std::fixed << std::setprecision(4)
        << dijkstraResult.executionTime
        << " | " << dijkstraResult.visited.size() << "\n";
    std::cout << std::left << std::setw(21) << "BFS"
        << "| " << std::setw(10) << std::fixed << std::setprecision(4)
        << bfsResult.executionTime
        << " | " << bfsResult.visited.size() << "\n";
    std::cout << std::left << std::setw(21) << "DFS"
        << "| " << std::setw(10) << std::fixed << std::setprecision(4)
        << dfsResult.executionTime
        << " | " << dfsResult.visited.size() << "\n";
}

void Menu::runInteractiveMode() {
    int choice;

    while (true) {
        displayMainMenu();
        std::cout << "Выбор: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            inputGraph();
            break;
        case 2:
            loadGraphFromFile();
            break;
        case 3:
            displayGraphInfo();
            break;
        case 4: {
            displayAlgorithmMenu();
            int algoChoice;
            std::cout << "Выбор: ";
            std::cin >> algoChoice;
            runAlgorithm(algoChoice);
            break;
        }
        case 5:
            compareAlgorithms();
            break;
        case 6:
            saveGraphToFile();
            break;
        case 7:
            TestRunner::runAllTests();
            break;
        case 8:
            exportGraphVisualization();
            break;
        case 0:
            std::cout << "\nДо свидания!\n";
            if (currentGraph) delete currentGraph;
            return;
        default:
            std::cout << "Неверный выбор!\n";
        }
    }
}
