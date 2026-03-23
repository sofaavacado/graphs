#ifndef TESTS_H
#define TESTS_H

#include "graph.h"
#include "algorithms.h"
#include <iostream>

class TestRunner {
public:
    static void runAllTests();

private:
    static int testsPassed;
    static int testsFailed;

    // Базовые тесты
    static void testGraphConstruction();
    static void testGraphEdges();
    static void testGraphNeighbors();
    static void testDijkstra();
    static void testBFS();
    static void testDFS();
    static void testConnectivityComponents();
    static void testMST();
    static void testSCC();
    static void testGraphColoring();

    // НОВЫЕ ТЕСТЫ: Граничные случаи
    static void testEdgeCases();
    static void testEmptyGraph();
    static void testSingleVertex();
    static void testTwoVertices();
    static void testIsolatedVertices();

    // НОВЫЕ ТЕСТЫ: Специальные графы
    static void testSpecialGraphs();
    static void testCompleteGraph();
    static void testStarGraph();
    static void testCycleGraph();

    // Вспомогательные функции
    static void assertEqual(int actual, int expected, const std::string& testName);
    static void assertEqual(double actual, double expected, const std::string& testName, double epsilon = 0.001);
    static void assertTrue(bool condition, const std::string& testName);
    static void printTestResult(bool passed, const std::string& testName);
};

#endif // TESTS_H
