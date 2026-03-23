#include "graph.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

Graph::Graph(bool directed) : isDirected(directed) {}

void Graph::addEdge(const std::string& v1, const std::string& v2, double weight) {
    vertices.insert(v1);
    vertices.insert(v2);

    edges[v1].push_back(v2);
    weights[{v1, v2}] = weight;

    if (!isDirected) {
        edges[v2].push_back(v1);
        weights[{v2, v1}] = weight;
    }
}

void Graph::addVertex(const std::string& v) {
    vertices.insert(v);
    if (edges.find(v) == edges.end()) {
        edges[v] = std::vector<std::string>();
    }
}

std::vector<std::string> Graph::getNeighbors(const std::string& v) const {
    auto it = edges.find(v);
    if (it != edges.end()) {
        return it->second;
    }
    return std::vector<std::string>();
}

double Graph::getWeight(const std::string& v1, const std::string& v2) const {
    auto it = weights.find({ v1, v2 });
    if (it != weights.end()) {
        return it->second;
    }
    return std::numeric_limits<double>::infinity();
}

const std::set<std::string>& Graph::getVertices() const {
    return vertices;
}

bool Graph::isDirectedGraph() const {
    return isDirected;
}

void Graph::print() const {
    std::cout << "\n=== Информация о графе ===\n";
    std::cout << "Тип: " << (isDirected ? "Ориентированный" : "Неориентированный") << "\n";
    std::cout << "Вершины (" << vertices.size() << "): ";
    for (const auto& v : vertices) {
        std::cout << v << " ";
    }
    std::cout << "\n\nРёбра:\n";

    for (const auto& v1 : vertices) {
        for (const auto& v2 : getNeighbors(v1)) {
            std::cout << "  " << v1 << " -> " << v2
                << " (вес: " << getWeight(v1, v2) << ")\n";
        }
    }
    std::cout << "\n";
}

Graph Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    bool isDirected = true;
    std::string line;

    if (std::getline(file, line)) {
        isDirected = (line.find("directed") != std::string::npos);
    }

    Graph graph(isDirected);

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string v1, v2;
        double weight = 1.0;

        if (iss >> v1 >> v2) {
            iss >> weight;
            graph.addEdge(v1, v2, weight);
        }
    }

    file.close();
    return graph;
}

void Graph::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    file << (isDirected ? "directed" : "undirected") << "\n";

    std::set<std::pair<std::string, std::string>> written;

    for (const auto& v1 : vertices) {
        for (const auto& v2 : getNeighbors(v1)) {
            if (isDirected || written.find({ v2, v1 }) == written.end()) {
                file << v1 << " " << v2 << " " << getWeight(v1, v2) << "\n";
                written.insert({ v1, v2 });
            }
        }
    }

    file.close();
}
