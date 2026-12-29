
#ifndef GRAPH_IO_HPP
#define GRAPH_IO_HPP

#include "Graph.hpp"
#include <fstream>
#include <string>
#include <stdexcept>

template <typename T = int64_t>
Graph<T> loadGraph(const std::string& filename) {
    std::ifstream fin(filename);

    if (!fin.is_open()) {
        throw std::runtime_error("无法打开图文件");
    }

    int vertexNum;
    int edgeNum;
    int type;

    if (!(fin >> vertexNum >> edgeNum >> type)) {
        throw std::runtime_error("图文件头格式错误");
    }

    if (vertexNum < 0 || edgeNum < 0) {
        throw std::invalid_argument("顶点数或边数不能为负");
    }

    if (type != 0 && type != 1) {
        throw std::invalid_argument("图类型必须为0或1");
    }

    Graph<T> graph(vertexNum, type == 1);

    for (int i = 0; i < edgeNum; ++i) {
        int u, v;
        T weight;

        if (!(fin >> u >> v >> weight)) {
            throw std::runtime_error("图文件边数据不完整或格式错误");
        }

        if (u < 0 || u >= vertexNum ||
            v < 0 || v >= vertexNum) {
            throw std::invalid_argument("边的顶点编号越界");
        }

        graph.addEdge(u, v, weight);
    }

    return graph;
}

template <typename T = int64_t>
void saveGraph(const std::string& filename, const Graph<T>& graph) {
    std::ofstream fout(filename);

    if (!fout.is_open()) {
        throw std::runtime_error("无法创建图文件");
    }

    fout << graph.getVertices() << " "
         << graph.getEdgeNum() << " "
         << (graph.isDirected() ? 1 : 0) << '\n';

    for (const Edge<T>& edge : graph.getEdgeList()) {
        fout << edge.u << " "
             << edge.v << " "
             << edge.weight << '\n';
    }

    if (!fout) {
        throw std::runtime_error("图文件写入失败");
    }
}

#endif
