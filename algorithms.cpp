#include "algorithms.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>

DijkstraResult GraphAlgorithms::dijkstra(const Graph& graph, const std::string& source) {
    auto startTime = std::chrono::high_resolution_clock::now();

    DijkstraResult result;
    const auto& vertices = graph.getVertices();

    for (const auto& v : vertices) {
        result.distances[v] = std::numeric_limits<double>::infinity();
    }
    result.distances[source] = 0;

    while (result.visited.size() < vertices.size()) {
        std::string minVertex;
        double minDist = std::numeric_limits<double>::infinity();

        for (const auto& v : vertices) {
            if (result.visited.find(v) == result.visited.end() &&
                result.distances[v] < minDist) {
                minVertex = v;
                minDist = result.distances[v];
            }
        }

        if (minDist == std::numeric_limits<double>::infinity()) break;

        result.visited.insert(minVertex);

        for (const auto& neighbor : graph.getNeighbors(minVertex)) {
            double weight = graph.getWeight(minVertex, neighbor);
            double newDist = result.distances[minVertex] + weight;

            if (newDist < result.distances[neighbor]) {
                result.distances[neighbor] = newDist;
                result.previous[neighbor] = minVertex;
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

TraversalResult GraphAlgorithms::bfs(const Graph& graph, const std::string& source) {
    auto startTime = std::chrono::high_resolution_clock::now();

    TraversalResult result;
    std::queue<std::string> queue;

    queue.push(source);
    result.visited.insert(source);

    while (!queue.empty()) {
        std::string v = queue.front();
        queue.pop();
        result.order.push_back(v);

        for (const auto& neighbor : graph.getNeighbors(v)) {
            if (result.visited.find(neighbor) == result.visited.end()) {
                result.visited.insert(neighbor);
                queue.push(neighbor);
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

void GraphAlgorithms::dfsHelper(const std::string& v, const Graph& graph,
    std::set<std::string>& visited,
    std::vector<std::string>& order) {
    visited.insert(v);
    order.push_back(v);

    for (const auto& neighbor : graph.getNeighbors(v)) {
        if (visited.find(neighbor) == visited.end()) {
            dfsHelper(neighbor, graph, visited, order);
        }
    }
}

TraversalResult GraphAlgorithms::dfs(const Graph& graph, const std::string& source) {
    auto startTime = std::chrono::high_resolution_clock::now();

    TraversalResult result;
    dfsHelper(source, graph, result.visited, result.order);

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

ComponentsResult GraphAlgorithms::findConnectivityComponents(const Graph& graph) {
    auto startTime = std::chrono::high_resolution_clock::now();

    ComponentsResult result;
    std::set<std::string> visited;
    const auto& vertices = graph.getVertices();

    for (const auto& v : vertices) {
        if (visited.find(v) == visited.end()) {
            std::vector<std::string> component;
            std::queue<std::string> queue;

            queue.push(v);
            visited.insert(v);

            while (!queue.empty()) {
                std::string curr = queue.front();
                queue.pop();
                component.push_back(curr);

                for (const auto& neighbor : graph.getNeighbors(curr)) {
                    if (visited.find(neighbor) == visited.end()) {
                        visited.insert(neighbor);
                        queue.push(neighbor);
                    }
                }
            }

            result.components.push_back(component);
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

MSTResult GraphAlgorithms::minimumSpanningTree(const Graph& graph) {
    auto startTime = std::chrono::high_resolution_clock::now();

    MSTResult result;
    result.totalWeight = 0;

    std::vector<std::tuple<double, std::string, std::string>> edges;
    std::set<std::pair<std::string, std::string>> addedEdges;

    for (const auto& v1 : graph.getVertices()) {
        for (const auto& v2 : graph.getNeighbors(v1)) {
            auto pair1 = std::make_pair(v1, v2);
            auto pair2 = std::make_pair(v2, v1);

            if (addedEdges.find(pair1) == addedEdges.end() &&
                addedEdges.find(pair2) == addedEdges.end()) {
                edges.push_back(std::make_tuple(graph.getWeight(v1, v2), v1, v2));
                addedEdges.insert(pair1);
            }
        }
    }

    std::sort(edges.begin(), edges.end());

    std::map<std::string, std::string> parent;
    for (const auto& v : graph.getVertices()) {
        parent[v] = v;
    }

    std::function<std::string(const std::string&)> find =
        [&](const std::string& v) -> std::string {
        if (parent[v] != v) {
            parent[v] = find(parent[v]);
        }
        return parent[v];
        };

    for (const auto& edge : edges) {
        double weight = std::get<0>(edge);
        std::string v1 = std::get<1>(edge);
        std::string v2 = std::get<2>(edge);

        std::string p1 = find(v1);
        std::string p2 = find(v2);

        if (p1 != p2) {
            parent[p1] = p2;
            result.edges.push_back(std::make_tuple(v1, v2, weight));
            result.totalWeight += weight;
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

void GraphAlgorithms::dfsHelper2(const std::string& v, const Graph& graph,
    std::set<std::string>& visited,
    std::vector<std::string>& component) {
    visited.insert(v);
    component.push_back(v);

    for (const auto& neighbor : graph.getNeighbors(v)) {
        if (visited.find(neighbor) == visited.end()) {
            dfsHelper2(neighbor, graph, visited, component);
        }
    }
}

ComponentsResult GraphAlgorithms::stronglyConnectedComponents(const Graph& graph) {
    auto startTime = std::chrono::high_resolution_clock::now();

    ComponentsResult result;
    std::set<std::string> visited;
    std::vector<std::string> finishOrder;

    std::function<void(const std::string&)> dfs1 =
        [&](const std::string& v) {
        visited.insert(v);
        for (const auto& neighbor : graph.getNeighbors(v)) {
            if (visited.find(neighbor) == visited.end()) {
                dfs1(neighbor);
            }
        }
        finishOrder.push_back(v);
        };

    for (const auto& v : graph.getVertices()) {
        if (visited.find(v) == visited.end()) {
            dfs1(v);
        }
    }

    Graph revGraph(true);
    for (const auto& v : graph.getVertices()) {
        revGraph.addVertex(v);
    }
    for (const auto& v1 : graph.getVertices()) {
        for (const auto& v2 : graph.getNeighbors(v1)) {
            revGraph.addEdge(v2, v1, graph.getWeight(v1, v2));
        }
    }

    visited.clear();
    for (int i = finishOrder.size() - 1; i >= 0; --i) {
        const auto& v = finishOrder[i];
        if (visited.find(v) == visited.end()) {
            std::vector<std::string> component;
            dfsHelper2(v, revGraph, visited, component);
            result.components.push_back(component);
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.executionTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    return result;
}

std::map<std::string, int> GraphAlgorithms::graphColoring(const Graph& graph) {
    std::map<std::string, int> colors;

    for (const auto& v : graph.getVertices()) {
        colors[v] = -1;
    }

    if (graph.getVertices().empty()) return colors;

    colors[*graph.getVertices().begin()] = 0;

    for (const auto& u : graph.getVertices()) {
        std::set<int> usedColors;

        for (const auto& neighbor : graph.getNeighbors(u)) {
            if (colors[neighbor] != -1) {
                usedColors.insert(colors[neighbor]);
            }
        }

        int color = 0;
        while (usedColors.find(color) != usedColors.end()) {
            color++;
        }
        colors[u] = color;
    }

    return colors;
}
