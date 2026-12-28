
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <cstdint>
#include <vector>
#include <stdexcept>
#include <utility>

template <typename T = int64_t>
struct Edge {
    int u;
    int v;
    T weight;
};

template <typename T = int64_t>
struct AdjEdge {
    int to;
    T weight;
};

template <typename T = int64_t>
class Graph {
private:
    int vertexNum;
    int edgeNum;
    bool directed;

    std::vector<Edge<T>> edges;

    std::vector<std::vector<AdjEdge<T>>> adjList;

    bool validVertex(int u) const;

public:
    Graph(int vertexNum, bool directed);

    ~Graph() = default;

    void addEdge(int u, int v, T weight);

    const std::vector<AdjEdge<T>>& getNeighbors(int u) const;

    const std::vector<Edge<T>>& getEdgeList() const;

    int getVertices() const;

    int getEdgeNum() const;

    bool hasEdge(int u, int v) const;

    bool isEmpty() const;

    bool isDirected() const;
};

template <typename T>
Graph<T>::Graph(int vertexNum, bool directed)
    : vertexNum(vertexNum),
      edgeNum(0),
      directed(directed) {

    if (vertexNum < 0) {
        throw std::invalid_argument("顶点数不能为负");
    }

    adjList.resize(vertexNum);
}

template <typename T>
bool Graph<T>::validVertex(int u) const {
    return u >= 0 && u < vertexNum;
}

template <typename T>
void Graph<T>::addEdge(int u, int v, T weight) {

    if (!validVertex(u) || !validVertex(v)) {
        throw std::invalid_argument("顶点不存在");
    }

    adjList[u].push_back({v, weight});

    if (!directed) {
        adjList[v].push_back({u, weight});
    }

    edges.push_back({u, v, weight});

    edgeNum++;
}

template <typename T>
const std::vector<AdjEdge<T>>&Graph<T>::getNeighbors(int u) const {

    if (!validVertex(u)) {
        throw std::invalid_argument("顶点不存在");
    }

    return adjList[u];
}

template <typename T>
const std::vector<Edge<T>>& Graph<T>::getEdgeList() const {
    return edges;
}

template <typename T>
int Graph<T>::getVertices() const {
    return vertexNum;
}

template <typename T>
int Graph<T>::getEdgeNum() const {
    return edgeNum;
}

template <typename T>
bool Graph<T>::hasEdge(int u, int v) const {

    if (!validVertex(u) || !validVertex(v)) {
        throw std::invalid_argument("顶点不存在");
    }

    for (const AdjEdge<T>& edge : adjList[u]) {
        if (edge.to == v) {
            return true;
        }
    }

    return false;
}

template <typename T>
bool Graph<T>::isEmpty() const {
    return vertexNum == 0;
}

template <typename T>
bool Graph<T>::isDirected() const {
    return directed;
}

#endif
