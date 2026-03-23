#include "tests.h"
#include <cmath>

int TestRunner::testsPassed = 0;
int TestRunner::testsFailed = 0;

void TestRunner::printTestResult(bool passed, const std::string& testName) {
    if (passed) {
        std::cout << "  + " << testName << " - PASSED\n";
        testsPassed++;
    }
    else {
        std::cout << "  !! " << testName << " - FAILED\n";
        testsFailed++;
    }
}

void TestRunner::assertEqual(int actual, int expected, const std::string& testName) {
    printTestResult(actual == expected, testName);
}

void TestRunner::assertEqual(double actual, double expected, const std::string& testName, double epsilon) {
    bool passed = (std::abs(actual - expected) < epsilon);
    printTestResult(passed, testName);
}

void TestRunner::assertTrue(bool condition, const std::string& testName) {
    printTestResult(condition, testName);
}

// ==================== БАЗОВЫЕ ТЕСТЫ ====================

void TestRunner::testGraphConstruction() {
    std::cout << "\n=== Тесты конструкции графа ===\n";

    Graph g(true);
    assertEqual((int)g.getVertices().size(), 0, "Пустой граф имеет 0 вершин");

    g.addVertex("A");
    g.addVertex("B");
    assertEqual((int)g.getVertices().size(), 2, "График с двумя вершинами");

    assertTrue(g.isDirectedGraph(), "Граф является ориентированным");

    Graph ug(false);
    assertTrue(!ug.isDirectedGraph(), "Граф является неориентированным");
}

void TestRunner::testGraphEdges() {
    std::cout << "\n=== Тесты рёбер графа ===\n";

    Graph g(true);
    g.addEdge("A", "B", 5.0);
    g.addEdge("B", "C", 3.0);

    assertEqual((int)g.getVertices().size(), 3, "График имеет 3 вершины");
    assertEqual(g.getWeight("A", "B"), 5.0, "Вес рёбра A->B равен 5");
    assertEqual(g.getWeight("B", "C"), 3.0, "Вес рёбра B->C равен 3");
}

void TestRunner::testGraphNeighbors() {
    std::cout << "\n=== Тесты соседей вершин ===\n";

    Graph g(true);
    g.addEdge("A", "B", 1);
    g.addEdge("A", "C", 1);
    g.addEdge("B", "D", 1);

    auto neighborsA = g.getNeighbors("A");
    assertEqual((int)neighborsA.size(), 2, "Вершина A имеет 2 соседей");

    auto neighborsB = g.getNeighbors("B");
    assertEqual((int)neighborsB.size(), 1, "Вершина B имеет 1 соседа");

    auto neighborsD = g.getNeighbors("D");
    assertEqual((int)neighborsD.size(), 0, "Вершина D имеет 0 соседей");
}

void TestRunner::testDijkstra() {
    std::cout << "\n=== Тесты алгоритма Дейкстры ===\n";

    Graph g(true);
    g.addEdge("A", "B", 4);
    g.addEdge("A", "C", 2);
    g.addEdge("B", "D", 5);
    g.addEdge("C", "D", 1);
    g.addEdge("C", "B", 1);

    DijkstraResult result = GraphAlgorithms::dijkstra(g, "A");

    assertEqual(result.distances.at("A"), 0.0, "Расстояние от A до A равно 0");
    assertEqual(result.distances.at("C"), 2.0, "Расстояние от A до C равно 2");
    assertEqual(result.distances.at("B"), 3.0, "Расстояние от A до B равно 3");
    assertEqual(result.distances.at("D"), 3.0, "Расстояние от A до D равно 3");
}

void TestRunner::testBFS() {
    std::cout << "\n=== Тесты BFS ===\n";

    Graph g(true);
    g.addEdge("A", "B", 1);
    g.addEdge("A", "C", 1);
    g.addEdge("B", "D", 1);
    g.addEdge("C", "D", 1);

    TraversalResult result = GraphAlgorithms::bfs(g, "A");

    assertEqual((int)result.order.size(), 4, "BFS посетил все 4 вершины");
    assertTrue(result.order[0] == "A", "BFS начинается с вершины A");
    assertTrue(result.executionTime >= 0.0, "Время выполнения неотрицательно");
}

void TestRunner::testDFS() {
    std::cout << "\n=== Тесты DFS ===\n";

    Graph g(true);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 1);
    g.addEdge("C", "D", 1);

    TraversalResult result = GraphAlgorithms::dfs(g, "A");

    assertEqual((int)result.order.size(), 4, "DFS посетил все 4 вершины");
    assertTrue(result.order[0] == "A", "DFS начинается с вершины A");
}

void TestRunner::testConnectivityComponents() {
    std::cout << "\n=== Тесты компонент связности ===\n";

    Graph g(false);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 1);
    g.addEdge("D", "E", 1);

    ComponentsResult result = GraphAlgorithms::findConnectivityComponents(g);

    assertEqual((int)result.components.size(), 2, "Граф имеет 2 компоненты связности");
    assertTrue(result.components[0].size() > 0, "Первая компонента непуста");
    assertTrue(result.components[1].size() > 0, "Вторая компонента непуста");
}

void TestRunner::testMST() {
    std::cout << "\n=== Тесты MST ===\n";

    Graph g(false);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 2);
    g.addEdge("A", "C", 3);
    g.addEdge("C", "D", 1);

    MSTResult result = GraphAlgorithms::minimumSpanningTree(g);

    assertEqual((int)result.edges.size(), 3, "MST содержит 3 рёбра для 4 вершин");
    assertTrue(result.totalWeight > 0.0, "Общий вес MST положителен");
}

void TestRunner::testSCC() {
    std::cout << "\n=== Тесты компонент сильной связности ===\n";

    Graph g(true);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 1);
    g.addEdge("C", "A", 1);
    g.addEdge("D", "E", 1);

    ComponentsResult result = GraphAlgorithms::stronglyConnectedComponents(g);

    assertTrue(result.components.size() >= 2, "Граф имеет минимум 2 SCC");
}

void TestRunner::testGraphColoring() {
    std::cout << "\n=== Тесты раскраски графа ===\n";

    Graph g(false);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 1);
    g.addEdge("C", "A", 1);

    auto colors = GraphAlgorithms::graphColoring(g);

    assertEqual((int)colors.size(), 3, "Все вершины раскрашены");
    assertTrue(colors.at("A") != colors.at("B"), "Соседние вершины A-B имеют разные цвета");
    assertTrue(colors.at("B") != colors.at("C"), "Соседние вершины B-C имеют разные цвета");
}

// ==================== ГРАНИЧНЫЕ СЛУЧАИ ====================

void TestRunner::testEmptyGraph() {
    std::cout << "\n=== Тест: Пустой граф ===\n";

    Graph g(false);

    assertEqual((int)g.getVertices().size(), 0, "Пустой граф: 0 вершин");

    // Компоненты связности на пустом графе
    auto components = GraphAlgorithms::findConnectivityComponents(g);
    assertEqual((int)components.components.size(), 0, "Пустой граф: 0 компонент связности");

    // MST на пустом графе
    auto mst = GraphAlgorithms::minimumSpanningTree(g);
    assertEqual((int)mst.edges.size(), 0, "Пустой граф: MST содержит 0 рёбер");
    assertEqual(mst.totalWeight, 0.0, "Пустой граф: вес MST равен 0");

    // Раскраска пустого графа
    auto colors = GraphAlgorithms::graphColoring(g);
    assertEqual((int)colors.size(), 0, "Пустой граф: 0 раскрашенных вершин");

    std::cout << "  BFS/DFS/Dijkstra на пустом графе не тестируются (нет начальной вершины)\n";
}


void TestRunner::testSingleVertex() {
    std::cout << "\n=== Тест: Одна вершина ===\n";

    Graph g(false);
    g.addVertex("A");

    assertEqual((int)g.getVertices().size(), 1, "Граф с 1 вершиной");

    // Дейкстра от A до A
    auto dijkstra = GraphAlgorithms::dijkstra(g, "A");
    assertEqual(dijkstra.distances.at("A"), 0.0, "Расстояние от A до A равно 0");

    // BFS
    auto bfs = GraphAlgorithms::bfs(g, "A");
    assertEqual((int)bfs.order.size(), 1, "BFS посетил 1 вершину");
    assertTrue(bfs.order[0] == "A", "BFS посетил вершину A");

    // Компоненты связности
    auto components = GraphAlgorithms::findConnectivityComponents(g);
    assertEqual((int)components.components.size(), 1, "Одна компонента связности");
    assertEqual((int)components.components[0].size(), 1, "Компонента содержит 1 вершину");

    // Раскраска
    auto colors = GraphAlgorithms::graphColoring(g);
    assertEqual((int)colors.size(), 1, "Раскраска: 1 вершина");
    assertEqual(colors.at("A"), 0, "Вершина A имеет цвет 0");
}

void TestRunner::testTwoVertices() {
    std::cout << "\n=== Тест: Две вершины ===\n";

    // Связанные
    Graph connected(false);
    connected.addEdge("A", "B", 5);

    assertEqual((int)connected.getVertices().size(), 2, "Связанный граф: 2 вершины");

    auto dijkstra = GraphAlgorithms::dijkstra(connected, "A");
    assertEqual(dijkstra.distances.at("B"), 5.0, "Расстояние A->B равно 5");

    auto components = GraphAlgorithms::findConnectivityComponents(connected);
    assertEqual((int)components.components.size(), 1, "Связанный граф: 1 компонента");

    // Несвязанные
    Graph disconnected(false);
    disconnected.addVertex("A");
    disconnected.addVertex("B");

    auto components2 = GraphAlgorithms::findConnectivityComponents(disconnected);
    assertEqual((int)components2.components.size(), 2, "Несвязанный граф: 2 компоненты");
}

void TestRunner::testIsolatedVertices() {
    std::cout << "\n=== Тест: Изолированные вершины ===\n";

    Graph g(false);
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 1);
    g.addVertex("D");  // Изолированная
    g.addVertex("E");  // Изолированная

    assertEqual((int)g.getVertices().size(), 5, "Граф с 5 вершинами");

    // Компоненты связности
    auto components = GraphAlgorithms::findConnectivityComponents(g);
    assertEqual((int)components.components.size(), 3, "3 компоненты: ABC, D, E");

    // BFS от A не достигнет D и E
    auto bfs = GraphAlgorithms::bfs(g, "A");
    assertEqual((int)bfs.order.size(), 3, "BFS посетил только ABC");

    // Раскраска (изолированные вершины можно покрасить в любой цвет)
    auto colors = GraphAlgorithms::graphColoring(g);
    assertEqual((int)colors.size(), 5, "Раскрашены все 5 вершин");
    assertTrue(colors.at("A") != colors.at("B"), "A и B разных цветов");
}

void TestRunner::testEdgeCases() {
    testEmptyGraph();
    testSingleVertex();
    testTwoVertices();
    testIsolatedVertices();
}

// ==================== СПЕЦИАЛЬНЫЕ ГРАФЫ ====================

void TestRunner::testCompleteGraph() {
    std::cout << "\n=== Тест: Полный граф K4 ===\n";

    // Полный граф K4 (все вершины связаны со всеми)
    Graph k4(false);
    k4.addEdge("1", "2", 1);
    k4.addEdge("1", "3", 1);
    k4.addEdge("1", "4", 1);
    k4.addEdge("2", "3", 1);
    k4.addEdge("2", "4", 1);
    k4.addEdge("3", "4", 1);

    assertEqual((int)k4.getVertices().size(), 4, "K4 имеет 4 вершины");

    // У каждой вершины 3 соседа
    auto neighbors1 = k4.getNeighbors("1");
    assertEqual((int)neighbors1.size(), 3, "Вершина 1 имеет 3 соседа");

    // MST полного графа K4 должен иметь 3 рёбра (n-1)
    auto mst = GraphAlgorithms::minimumSpanningTree(k4);
    assertEqual((int)mst.edges.size(), 3, "MST полного графа K4: 3 рёбра");
    assertEqual(mst.totalWeight, 3.0, "Вес MST K4 равен 3");

    // Раскраска K4 требует 4 цвета (хроматическое число полного графа = n)
    auto colors = GraphAlgorithms::graphColoring(k4);
    assertEqual((int)colors.size(), 4, "K4: все 4 вершины раскрашены");

    // Все вершины должны быть разных цветов
    assertTrue(colors.at("1") != colors.at("2"), "1 и 2 разных цветов");
    assertTrue(colors.at("1") != colors.at("3"), "1 и 3 разных цветов");
    assertTrue(colors.at("1") != colors.at("4"), "1 и 4 разных цветов");
    assertTrue(colors.at("2") != colors.at("3"), "2 и 3 разных цветов");

    // Одна компонента связности
    auto components = GraphAlgorithms::findConnectivityComponents(k4);
    assertEqual((int)components.components.size(), 1, "K4 полностью связан: 1 компонента");
}

void TestRunner::testStarGraph() {
    std::cout << "\n=== Тест: Граф-звезда ===\n";

    // Звезда: один центр, 4 луча
    Graph star(false);
    star.addEdge("Center", "A", 1);
    star.addEdge("Center", "B", 2);
    star.addEdge("Center", "C", 3);
    star.addEdge("Center", "D", 4);

    assertEqual((int)star.getVertices().size(), 5, "Звезда: 5 вершин");

    // Центр имеет 4 соседа
    auto centerNeighbors = star.getNeighbors("Center");
    assertEqual((int)centerNeighbors.size(), 4, "Центр имеет 4 соседа");

    // Периферийные вершины имеют 1 соседа (центр)
    auto aNeighbors = star.getNeighbors("A");
    assertEqual((int)aNeighbors.size(), 1, "A имеет 1 соседа (Center)");

    // MST звезды = сам граф (все рёбра необходимы)
    auto mst = GraphAlgorithms::minimumSpanningTree(star);
    assertEqual((int)mst.edges.size(), 4, "MST звезды: 4 рёбра");
    assertEqual(mst.totalWeight, 10.0, "Вес MST звезды: 1+2+3+4=10");

    // Раскраска звезды требует 2 цвета
    auto colors = GraphAlgorithms::graphColoring(star);
    assertEqual((int)colors.size(), 5, "Звезда: 5 вершин раскрашены");

    // Периферийные вершины могут быть одного цвета (не соседи)
    assertTrue(colors.at("A") == colors.at("B"), "A и B одного цвета (не соседи)");
    assertTrue(colors.at("Center") != colors.at("A"), "Center и A разных цветов");

    // BFS от центра достигает всех за 2 уровня
    auto bfs = GraphAlgorithms::bfs(star, "Center");
    assertEqual((int)bfs.order.size(), 5, "BFS от центра посетил все 5 вершин");
}

void TestRunner::testCycleGraph() {
    std::cout << "\n=== Тест: Граф-цикл ===\n";

    // Цикл нечётной длины (5 вершин): A-B-C-D-E-A
    Graph cycle5(false);
    cycle5.addEdge("A", "B", 1);
    cycle5.addEdge("B", "C", 1);
    cycle5.addEdge("C", "D", 1);
    cycle5.addEdge("D", "E", 1);
    cycle5.addEdge("E", "A", 1);

    assertEqual((int)cycle5.getVertices().size(), 5, "Цикл C5: 5 вершин");

    // Каждая вершина имеет 2 соседа
    auto aNeighbors = cycle5.getNeighbors("A");
    assertEqual((int)aNeighbors.size(), 2, "В цикле каждая вершина имеет 2 соседа");

    // MST цикла: n-1 = 4 рёбра (нужно убрать 1 ребро)
    auto mst = GraphAlgorithms::minimumSpanningTree(cycle5);
    assertEqual((int)mst.edges.size(), 4, "MST цикла C5: 4 рёбра");
    assertEqual(mst.totalWeight, 4.0, "Вес MST цикла C5: 4");

    // Раскраска цикла нечётной длины требует 3 цвета
    auto colors = GraphAlgorithms::graphColoring(cycle5);
    assertEqual((int)colors.size(), 5, "Цикл C5: все раскрашены");
    assertTrue(colors.at("A") != colors.at("B"), "Соседи A-B разных цветов");
    assertTrue(colors.at("B") != colors.at("C"), "Соседи B-C разных цветов");

    // Цикл чётной длины (4 вершины)
    Graph cycle4(false);
    cycle4.addEdge("1", "2", 1);
    cycle4.addEdge("2", "3", 1);
    cycle4.addEdge("3", "4", 1);
    cycle4.addEdge("4", "1", 1);

    auto colors4 = GraphAlgorithms::graphColoring(cycle4);
    assertEqual((int)colors4.size(), 4, "Цикл C4: все раскрашены");
    // Цикл чётной длины - двудольный граф, требует 2 цвета
    assertTrue(colors4.at("1") == colors4.at("3"), "В C4 противоположные вершины одного цвета");
    assertTrue(colors4.at("2") == colors4.at("4"), "В C4 противоположные вершины одного цвета");
}

void TestRunner::testSpecialGraphs() {
    testCompleteGraph();
    testStarGraph();
    testCycleGraph();
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================

void TestRunner::runAllTests() {
    std::cout << "\n+========================================+\n";
    std::cout << "|    ЗАПУСК НАБОРА ТЕСТОВ               |\n";
    std::cout << "+========================================+\n";

    testsPassed = 0;
    testsFailed = 0;

    // Базовые тесты
    testGraphConstruction();
    testGraphEdges();
    testGraphNeighbors();
    testDijkstra();
    testBFS();
    testDFS();
    testConnectivityComponents();
    testMST();
    testSCC();
    testGraphColoring();

    // НОВЫЕ ТЕСТЫ
    testEdgeCases();
    testSpecialGraphs();

    std::cout << "\n+========================================+\n";
    std::cout << "|       РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ         |\n";
    std::cout << "+========================================+\n";
    std::cout << "| Пройдено:  " << testsPassed << "                          |\n";
    std::cout << "| Ошибок:    " << testsFailed << "                          |\n";
    std::cout << "+========================================+\n";

    if (testsFailed == 0) {
        std::cout << "|   ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!   |\n";
    }
    else {
        std::cout << "|   НЕКОТОРЫЕ ТЕСТЫ НЕ ПРОШЛИ     |\n";
    }
    std::cout << "+========================================+\n";
}
