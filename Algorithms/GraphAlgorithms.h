#ifndef GRAPHALGORITHMS_H
#define GRAPHALGORITHMS_H

#include <expected>
#include <vector>
#include <algorithm>
#include <cmath>
#include <functional>
#include "Graph.h"
#include "PriorityQueue.h"

namespace graph_algo {

enum class AlgoError {
    PathNotFound,
    GraphNotConnected,
    CycleDetected,
    NotADirectedGraph,
    NotAnUndirectedGraph,
    NodeNotFound
};

struct PathResult {
    ArraySequence<GUID> path;
    double totalTime;
    double totalCost;
    int totalTransfers;
};


template<typename U, typename T>
std::expected<PathResult, AlgoError>
dijkstra(const Graph<U, T>& graph, const GUID& start, const GUID& end,
         double startTime = 0.0) {

    if (!graph.containsNode(start) || !graph.containsNode(end)) {
        return std::unexpected(AlgoError::NodeNotFound);
    }
    if (start == end) {
        PathResult res;
        res.path.Append(start);
        res.totalTime = 0.0;
        res.totalCost = 0.0;
        res.totalTransfers = 0;
        return res;
    }

    PriorityQueue<GUID, double> pq;
    HashTable<GUID, double> dist;
    HashTable<GUID, GUID> prev;
    HashTable<GUID, bool> visited;

    dist.add(start, startTime);
    pq.enqueue(start, startTime);

    while (!pq.isEmpty()) {
        auto currentOpt = pq.dequeue();
        if (!currentOpt.has_value()) break;
        GUID current = currentOpt.value();

        if (visited.containsKey(current)) continue;
        visited.add(current, true);
        if (current == end) break;

        double currentTime = dist.get(current);
        auto nbRes = graph.getNeighbors(current);
        if (!nbRes.has_value()) continue;
        auto neighbors = nbRes.value();

        for (int i = 0; i < neighbors.GetLength(); ++i) {
            auto [neighborId, edgeData] = neighbors[i];
            double travelTime = edgeData.getTime(currentTime);
            double newTime = currentTime + travelTime;

            if (!dist.containsKey(neighborId) || newTime < dist.get(neighborId)) {
                dist.add(neighborId, newTime);
                prev.add(neighborId, current);
                pq.enqueue(neighborId, newTime);
            }
        }
    }

    if (!dist.containsKey(end)) {
        return std::unexpected(AlgoError::PathNotFound);
    }

    PathResult result;
    result.totalTime = dist.get(end);
    result.totalCost = 0;
    result.totalTransfers = 0;

    GUID curr = end;
    while (curr != start) {
        result.path.Prepend(curr);
        GUID parent = prev.get(curr);
        auto edgeRes = graph.getEdge(parent, curr);
        if (edgeRes.has_value()) {
            result.totalCost += edgeRes.value().getCost();
            result.totalTransfers += edgeRes.value().getTransfers();
        }
        curr = parent;
    }
    result.path.Prepend(start);
    return result;
}


template<typename U, typename T>
ArraySequence<ArraySequence<GUID>>
getConnectedComponents(const Graph<U, T>& graph) {
    ArraySequence<ArraySequence<GUID>> components;
    HashTable<GUID, bool> visited;
    auto allNodes = graph.getAllNodes();

    for (int i = 0; i < allNodes.GetLength(); ++i) {
        GUID startNode = allNodes[i].first;
        if (visited.containsKey(startNode)) continue;

        ArraySequence<GUID> component;
        ArraySequence<GUID> queue;
        queue.Append(startNode);
        visited.add(startNode, true);

        int head = 0;
        while (head < queue.GetLength()) {
            GUID current = queue[head++];
            component.Append(current);
            auto nbRes = graph.getNeighbors(current);
            if (!nbRes.has_value()) continue;
            auto neighbors = nbRes.value();
            for (int j = 0; j < neighbors.GetLength(); ++j) {
                GUID nb = neighbors[j].first;
                if (!visited.containsKey(nb)) {
                    visited.add(nb, true);
                    queue.Append(nb);
                }
            }
        }
        components.Append(component);
    }
    return components;
}


template<typename U, typename T>
std::expected<ArraySequence<GUID>, AlgoError>
topologicalSort(const Graph<U, T>& graph) {
    if (!graph.isDirected()) return std::unexpected(AlgoError::NotADirectedGraph);

    HashTable<GUID, int> inDegree;
    auto allNodes = graph.getAllNodes();
    auto allEdges = graph.getAllEdges();

    for (int i = 0; i < allNodes.GetLength(); ++i) {
        inDegree.add(allNodes[i].first, 0);
    }
    for (int i = 0; i < allEdges.GetLength(); ++i) {
        GUID to = std::get<1>(allEdges[i]);
        inDegree.add(to, inDegree.get(to) + 1);
    }

    ArraySequence<GUID> queue;
    for (int i = 0; i < allNodes.GetLength(); ++i) {
        if (inDegree.get(allNodes[i].first) == 0) {
            queue.Append(allNodes[i].first);
        }
    }

    ArraySequence<GUID> result;
    int head = 0;
    while (head < queue.GetLength()) {
        GUID current = queue[head++];
        result.Append(current);
        auto nbRes = graph.getNeighbors(current);
        if (!nbRes.has_value()) continue;
        auto neighbors = nbRes.value();
        for (int i = 0; i < neighbors.GetLength(); ++i) {
            GUID nb = neighbors[i].first;
            int newDeg = inDegree.get(nb) - 1;
            inDegree.add(nb, newDeg);
            if (newDeg == 0) queue.Append(nb);
        }
    }

    if (result.GetLength() != allNodes.GetLength()) {
        return std::unexpected(AlgoError::CycleDetected);
    }
    return result;
}

template<typename U, typename T>
std::expected<ArraySequence<std::tuple<GUID, GUID, T>>, AlgoError>
kruskalMST(const Graph<U, T>& graph) {
    if (graph.isDirected()) return std::unexpected(AlgoError::NotAnUndirectedGraph);

    auto allEdges = graph.getAllEdges();
    auto allNodes = graph.getAllNodes();

    std::vector<std::tuple<GUID, GUID, T>> sorted;
    for (int i = 0; i < allEdges.GetLength(); ++i) sorted.push_back(allEdges[i]);
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) {
                  return std::get<2>(a).getTime(0) < std::get<2>(b).getTime(0);
              });

    HashTable<GUID, GUID> parent;
    for (int i = 0; i < allNodes.GetLength(); ++i) {
        parent.add(allNodes[i].first, allNodes[i].first);
    }

    auto findRoot = [&](GUID node) {
        GUID root = node;
        while (parent.get(root) != root) root = parent.get(root);
        while (node != root) {
            GUID next = parent.get(node);
            parent.add(node, root);
            node = next;
        }
        return root;
    };

    ArraySequence<std::tuple<GUID, GUID, T>> mst;
    for (const auto& e : sorted) {
        GUID from = std::get<0>(e);
        GUID to = std::get<1>(e);
        GUID rf = findRoot(from), rt = findRoot(to);
        if (rf != rt) {
            mst.Append(e);
            parent.add(rf, rt);
        }
    }

    if (mst.GetLength() != allNodes.GetLength() - 1) {
        return std::unexpected(AlgoError::GraphNotConnected);
    }
    return mst;
}


template<typename U, typename T>
ArraySequence<ArraySequence<GUID>>
tarjanSCC(const Graph<U, T>& graph) {
    ArraySequence<ArraySequence<GUID>> sccList;
    if (!graph.isDirected()) return sccList;

    HashTable<GUID, int> index;
    HashTable<GUID, int> lowlink;
    HashTable<GUID, bool> onStack;
    ArraySequence<GUID> stack;
    int currentIndex = 0;

    std::function<void(GUID)> strongConnect = [&](GUID v) {
        index.add(v, currentIndex);
        lowlink.add(v, currentIndex);
        currentIndex++;
        stack.Append(v);
        onStack.add(v, true);

        auto nbRes = graph.getNeighbors(v);
        if (nbRes.has_value()) {
            auto neighbors = nbRes.value();
            for (int i = 0; i < neighbors.GetLength(); ++i) {
                GUID w = neighbors[i].first;
                if (!index.containsKey(w)) {
                    strongConnect(w);
                    lowlink.add(v, std::min(lowlink.get(v), lowlink.get(w)));
                } else if (onStack.containsKey(w) && onStack.get(w)) {
                    lowlink.add(v, std::min(lowlink.get(v), index.get(w)));
                }
            }
        }

        if (lowlink.get(v) == index.get(v)) {
            ArraySequence<GUID> scc;
            GUID w;
            do {
                w = stack.GetLast();
                stack.RemoveAt(stack.GetLength() - 1);
                onStack.add(w, false);
                scc.Append(w);
            } while (w != v);
            sccList.Append(scc);
        }
    };

    auto allNodes = graph.getAllNodes();
    for (int i = 0; i < allNodes.GetLength(); ++i) {
        GUID id = allNodes[i].first;
        if (!index.containsKey(id)) strongConnect(id);
    }
    return sccList;
}


template<typename U, typename T>
ArraySequence<PathResult>
paretoSearch(const Graph<U, T>& graph, const GUID& start, const GUID& end) {
    ArraySequence<PathResult> front;
    ArraySequence<std::pair<GUID, PathResult>> queue;

    PathResult init;
    init.path.Append(start);
    init.totalTime = 0; init.totalCost = 0; init.totalTransfers = 0;
    queue.Append({start, init});

    int head = 0, iterations = 0;
    const int MAX_ITER = 10000;

    while (head < queue.GetLength() && iterations++ < MAX_ITER) {
        auto [current, currentPath] = queue[head++];
        if (current == end) {
            bool dominated = false;
            for (int i = 0; i < front.GetLength(); ++i) {
                auto& p = front[i];
                if (p.totalTime <= currentPath.totalTime &&
                    p.totalCost <= currentPath.totalCost) {
                    dominated = true; break;
                }
            }
            if (!dominated) {
                ArraySequence<PathResult> newFront;
                for (int i = 0; i < front.GetLength(); ++i) {
                    auto& p = front[i];
                    if (!(currentPath.totalTime <= p.totalTime &&
                          currentPath.totalCost <= p.totalCost)) {
                        newFront.Append(p);
                    }
                }
                newFront.Append(currentPath);
                front = newFront;
            }
            continue;
        }

        auto nbRes = graph.getNeighbors(current);
        if (!nbRes.has_value()) continue;
        auto neighbors = nbRes.value();
        for (int i = 0; i < neighbors.GetLength(); ++i) {
            auto [nb, edgeData] = neighbors[i];
            PathResult np = currentPath;
            np.path.Append(nb);
            np.totalTime += edgeData.getTime(currentPath.totalTime);
            np.totalCost += edgeData.getCost();
            np.totalTransfers += edgeData.getTransfers();
            queue.Append({nb, np});
        }
    }
    return front;
}

}

#endif // GRAPHALGORITHMS_H
