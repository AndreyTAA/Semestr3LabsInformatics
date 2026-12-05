#ifndef GRAPH_H
#define GRAPH_H

#include <expected>
#include <utility>
#include <tuple>
#include <string>
#include "GUID.h"
#include "HashTable.h"
#include "ArraySequence.h"
#include "ShrdPtr.h"

enum class GraphError {
    NodeAlreadyExists,
    NodeNotFound,
    EdgeAlreadyExists,
    EdgeNotFound,
    InvalidOperation
};
// структура искользуется для хранения набора объектов класс с логикой
template<typename U , typename T>
class Graph {
private:

    struct Node {
        GUID id;
        U data;
        Node();
        Node(const GUID& i, const U& d);
    };

    struct Edge {
        GUID from;
        GUID to;
        T data;
        Edge();
        Edge(const GUID& f, const GUID& t, const T& d);
    };


    HashTable<GUID, ShrdPtr<Node>> nodes_;
    HashTable<std::pair<GUID, GUID>, Edge> edges_;
    bool isDirected_;
    std::pair<GUID, GUID> normalizeKey(const GUID& from, const GUID& to) const;

public:
    Graph(bool isDirected = false);


    bool isDirected() const;
    size_t getNodeCount() const;
    size_t getEdgeCount() const;
    bool containsNode(const GUID& id) const;


    std::expected<GUID, GraphError> addNode(const U& data);
    std::expected<void, GraphError> addNodeWithId(const GUID& id, const U& data);
    std::expected<void, GraphError> removeNode(const GUID& id);
    std::expected<U, GraphError> getNode(const GUID& id) const;
    ArraySequence<std::pair<GUID, U>> getAllNodes() const;


    std::expected<void, GraphError> addEdge(const GUID& from, const GUID& to, const T& data);
    std::expected<void, GraphError> removeEdge(const GUID& from, const GUID& to);
    std::expected<T, GraphError> getEdge(const GUID& from, const GUID& to) const;
    ArraySequence<std::tuple<GUID, GUID, T>> getAllEdges() const;
    std::expected<ArraySequence<std::pair<GUID, T>>, GraphError>
    getNeighbors(const GUID& id) const;
};


template<typename U, typename T>
Graph<U, T>::Node::Node() : id(), data() {}

template<typename U, typename T>
Graph<U, T>::Node::Node(const GUID& i, const U& d) : id(i), data(d) {}


template<typename U, typename T>
Graph<U, T>::Edge::Edge() : from(), to(), data() {}

template<typename U, typename T>
Graph<U, T>::Edge::Edge(const GUID& f, const GUID& t, const T& d)
    : from(f), to(t), data(d) {}


template<typename U, typename T>
Graph<U, T>::Graph(bool isDirected) : isDirected_(isDirected) {}


template<typename U, typename T>
std::pair<GUID, GUID>
Graph<U, T>::normalizeKey(const GUID& from, const GUID& to) const {
    if (!isDirected_ && to.toString() < from.toString()) {
        return {to, from};
    }
    return {from, to};
}

// --- Простые запросы ---
template<typename U, typename T>
bool Graph<U, T>::isDirected() const { return isDirected_; }

template<typename U, typename T>
size_t Graph<U, T>::getNodeCount() const { return nodes_.getCount(); }

template<typename U, typename T>
size_t Graph<U, T>::getEdgeCount() const { return edges_.getCount(); }

template<typename U, typename T>
bool Graph<U, T>::containsNode(const GUID& id) const {
    return nodes_.containsKey(id);
}


template<typename U, typename T>
std::expected<GUID, GraphError>
Graph<U, T>::addNode(const U& data) {
    GUID id;
    if (nodes_.containsKey(id)) {
        return std::unexpected(GraphError::NodeAlreadyExists);
    }
    nodes_.add(id, makeShrd<Node>(id, data));
    return id;
}

template<typename U, typename T>
std::expected<void, GraphError>
Graph<U, T>::addNodeWithId(const GUID& id, const U& data) {
    if (nodes_.containsKey(id)) {
        return std::unexpected(GraphError::NodeAlreadyExists);
    }
    nodes_.add(id, makeShrd<Node>(id, data));
    return {};
}

template<typename U, typename T>
std::expected<void, GraphError>
Graph<U, T>::removeNode(const GUID& id) {
    if (!nodes_.containsKey(id)) {
        return std::unexpected(GraphError::NodeNotFound);
    }

    ArraySequence<std::pair<GUID, GUID>> toRemove;
    edges_.forEach([&](const std::pair<GUID, GUID>& key, const Edge&) {
        if (key.first == id || key.second == id) {
            toRemove.Append(key);
        }
    });
    for (int i = 0; i < toRemove.GetLength(); ++i) {
        edges_.remove(toRemove[i]);
    }
    nodes_.remove(id);
    return {};
}

template<typename U, typename T>
std::expected<U, GraphError>
Graph<U, T>::getNode(const GUID& id) const {
    if (!nodes_.containsKey(id)) {
        return std::unexpected(GraphError::NodeNotFound);
    }
    return nodes_.get(id)->data;
}

template<typename U, typename T>
ArraySequence<std::pair<GUID, U>>
Graph<U, T>::getAllNodes() const {
    ArraySequence<std::pair<GUID, U>> result;
    nodes_.forEach([&](const GUID& id, const ShrdPtr<Node>& node) {
        result.Append({id, node->data});
    });
    return result;
}


template<typename U, typename T>
std::expected<void, GraphError>
Graph<U, T>::addEdge(const GUID& from, const GUID& to, const T& data) {
    if (!nodes_.containsKey(from) || !nodes_.containsKey(to)) {
        return std::unexpected(GraphError::NodeNotFound);
    }
    auto key = normalizeKey(from, to);
    if (edges_.containsKey(key)) {
        return std::unexpected(GraphError::EdgeAlreadyExists);
    }
    edges_.add(key, Edge(key.first, key.second, data));
    return {};
}

template<typename U, typename T>
std::expected<void, GraphError>
Graph<U, T>::removeEdge(const GUID& from, const GUID& to) {
    auto key = normalizeKey(from, to);
    if (!edges_.containsKey(key)) {
        return std::unexpected(GraphError::EdgeNotFound);
    }
    edges_.remove(key);
    return {};
}

template<typename U, typename T>
std::expected<T, GraphError>
Graph<U, T>::getEdge(const GUID& from, const GUID& to) const {
    auto key = normalizeKey(from, to);
    if (!edges_.containsKey(key)) {
        return std::unexpected(GraphError::EdgeNotFound);
    }
    return edges_.get(key).data;
}

template<typename U, typename T>
ArraySequence<std::tuple<GUID, GUID, T>>
Graph<U, T>::getAllEdges() const {
    ArraySequence<std::tuple<GUID, GUID, T>> result;
    edges_.forEach([&](const std::pair<GUID, GUID>& key, const Edge& edge) {
        result.Append({key.first, key.second, edge.data});
    });
    return result;
}

template<typename U, typename T>
std::expected<ArraySequence<std::pair<GUID, T>>, GraphError>
Graph<U, T>::getNeighbors(const GUID& id) const {
    if (!nodes_.containsKey(id)) {
        return std::unexpected(GraphError::NodeNotFound);
    }
    ArraySequence<std::pair<GUID, T>> neighbors;
    edges_.forEach([&](const std::pair<GUID, GUID>& key, const Edge& edge) {
        if (key.first == id) {
            neighbors.Append({key.second, edge.data});
        } else if (!isDirected_ && key.second == id) {
            neighbors.Append({key.first, edge.data});
        }
    });
    return neighbors;
}

#endif // GRAPH_H
