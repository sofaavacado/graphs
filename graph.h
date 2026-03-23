#ifndef GRAPH_H
#define GRAPH_H

#include <map>
#include <set>
#include <vector>
#include <string>
#include <limits>

class Graph {
private:
    bool isDirected;
    std::set<std::string> vertices;
    std::map<std::string, std::vector<std::string>> edges;
    std::map<std::pair<std::string, std::string>, double> weights;

public:
    Graph(bool directed = true);

    void addEdge(const std::string& v1, const std::string& v2, double weight = 1.0);
    void addVertex(const std::string& v);

    std::vector<std::string> getNeighbors(const std::string& v) const;
    double getWeight(const std::string& v1, const std::string& v2) const;

    const std::set<std::string>& getVertices() const;
    bool isDirectedGraph() const;

    void print() const;

    // Работа с файлами
    static Graph loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;
};

#endif // GRAPH_H
