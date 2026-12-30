#pragma once

#include "Graph.hpp"
#include "indexedPQ.hpp"

#include <stdexcept>
#include <vector>
#include <cstdint>
#include <limits>

namespace pq_lab{

template <typename T,std::size_t D>
class Prim{
private:
   const Graph<T>& graph;

    std::vector<T> dist;
    std::vector<int> parent;
    std::vector<bool> marked;
    std::vector<bool> keySet;

    std::vector<Edge<T>> mstEdges;
    T totalWeight;

    void run(int start);
    void visit(int v,IndexMinPQ<T,D>& pq);

public:
    explicit Prim(const Graph<T>& graph,int start=0);
    bool connected() const;
    const std::vector<Edge<T>>& getMST() const;
    T getTotalWeight() const;
    int getMSTSize() const;
};

}

#include "Prim.tpp"