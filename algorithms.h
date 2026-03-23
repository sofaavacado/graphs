#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "graph.h"
#include <vector>
#include <map>
#include <set>
#include <chrono>

struct DijkstraResult {
    std::map<std::string, double> distances;
    std::map<std::string, std::string> previous;
    std::set<std::string> visited;
    double executionTime;
};

struct TraversalResult {
    std::vector<std::string> order;
    std::set<std::string> visited;
    double executionTime;
};

struct ComponentsResult {
    std::vector<std::vector<std::string>> components;
    double executionTime;
};

struct MSTResult {
    std::vector<std::tuple<std::string, std::string, double>> edges;
    double totalWeight;
    double executionTime;
};

class GraphAlgorithms {
public:
    static DijkstraResult dijkstra(const Graph& graph, const std::string& source);
    static TraversalResult bfs(const Graph& graph, const std::string& source);
    static TraversalResult dfs(const Graph& graph, const std::string& source);
    static ComponentsResult findConnectivityComponents(const Graph& graph);
    static MSTResult minimumSpanningTree(const Graph& graph);
    static ComponentsResult stronglyConnectedComponents(const Graph& graph);
    static std::map<std::string, int> graphColoring(const Graph& graph);

private:
    static void dfsHelper(const std::string& v, const Graph& graph,
        std::set<std::string>& visited, std::vector<std::string>& order);

    static void dfsHelper2(const std::string& v, const Graph& graph,
        std::set<std::string>& visited, std::vector<std::string>& component);
};

#endif // ALGORITHMS_H
