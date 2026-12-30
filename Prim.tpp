#include "Prim.hpp"

using namespace pq_lab;

template<typename T, std::size_t D>
// Prim 构造函数
Prim<T,D>::Prim(const Graph<T>& graph, int start)
    : graph(graph), totalWeight(0) {

    int n = graph.getVertices();

    // Prim 只能用于无向图
    if (graph.isDirected()) {
        throw std::invalid_argument("Prim requires an undirected graph");
    }

    // 检查图是否为空
    if (n == 0) {
        throw std::invalid_argument("Graph is empty");
    }

    // 检查起点是否合法
    if (start < 0 || start >= n) {
        throw std::invalid_argument("Invalid start vertex");
    }

    // 初始化辅助数组
    dist.assign(n, T{});
    parent.assign(n, -1);
    marked.assign(n, false);
    keySet.assign(n, false);

    // 起点到自身的连接代价为0
    dist[start] = 0;
    keySet[start] = true;

    // 开始执行 Prim 算法
    run(start);
}


// 访问顶点 v，更新它的所有邻接顶点
template<typename T, std::size_t D>
void Prim<T, D>::visit(int v, IndexMinPQ<T, D>& pq) {

    // 将当前顶点加入最小生成树
    marked[v] = true;

    // 遍历 v 的所有邻接边
    for (const AdjEdge<T>& edge : graph.getNeighbors(v)) {

        int w = edge.to;

        // 如果 w 已经加入 MST，则跳过
        if (marked[w]) {
            continue;
        }

        // 找到一条更轻的连接边
        if (!keySet[w] || edge.weight < dist[w]) {

            // 更新最小连接边权
            dist[w] = edge.weight;
            keySet[w] = true;

            // 记录 w 在 MST 中的父节点
            parent[w] = v;

            // 如果 w 已经在优先队列中，则降低优先级
            if (pq.contains(w)) {
                pq.decreaseKey(w, edge.weight);
            }
            // 否则将 w 插入优先队列
            else {
                pq.insert(w, edge.weight);
            }
        }
    }
}


// Prim 算法主体
template<typename T, std::size_t D>
void Prim<T, D>::run(int start) {

    int n = graph.getVertices();

    // 创建索引最小优先队列
    IndexMinPQ<T, D> pq(n);

    // 将起点加入优先队列
    pq.insert(start, 0);

    // 优先队列不为空时持续执行
    while (!pq.empty()) {

        // 取出当前连接代价最小的顶点
        int v = pq.popMin();

        // 如果该顶点不是起点，将对应边加入 MST
        if (parent[v] != -1) {

            mstEdges.push_back({
                parent[v],
                v,
                dist[v]
            });

            // 累加最小生成树总权重
            totalWeight += dist[v];
        }

        // 访问当前顶点，更新邻接顶点
        visit(v, pq);
    }

    // 如果 MST 边数不足 n-1，说明图不连通
    if (mstEdges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::runtime_error("Graph is disconnected");
    }
}


// 判断图是否连通
template<typename T, std::size_t D>
bool Prim<T, D>::connected() const {
    return mstEdges.size() ==
           static_cast<std::size_t>(graph.getVertices() - 1);
}


// 获取最小生成树的边
template<typename T, std::size_t D>
const std::vector<Edge<T>>& Prim<T, D>::getMST() const {
    return mstEdges;
}


// 获取最小生成树的总权重
template<typename T, std::size_t D>
T Prim<T, D>::getTotalWeight() const {
    return totalWeight;
}


template<typename T, std::size_t D>
int Prim<T, D>::getMSTSize() const {
    return static_cast<int>(mstEdges.size());
}