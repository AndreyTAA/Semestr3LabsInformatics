#include <iostream>
#include <cassert>
#include <cmath>
#include "Core/Graph.h"
#include "Algorithms/GraphAlgorithms.h"
#include "Core/GraphGenerator.h"

// --- Мини-фреймворк для тестов ---
int testsPassed = 0;
int testsFailed = 0;

#define ASSERT_TRUE(condition, message) \
if (condition) { testsPassed++; } \
    else { std::cerr << "[FAIL] " << message << " (Line: " << __LINE__ << ")\n"; testsFailed++; }

#define ASSERT_FALSE(condition, message) \
ASSERT_TRUE(!(condition), message)

#define ASSERT_EQ(val1, val2, message) \
ASSERT_TRUE((val1) == (val2), message)

#define ASSERT_NEAR(val1, val2, epsilon, message) \
ASSERT_TRUE(std::abs((val1) - (val2)) < (epsilon), message)


void testGraphStructure() {
    std::cout << "--- Testing Graph Structure ---\n";
    Graph g(true); // Ориентированный

    GUID id1, id2, id3;
    Node n1(id1, "A", NodeType::Depot);
    Node n2(id2, "B", NodeType::Client);
    Node n3(id3, "C", NodeType::Crossing);

    // Добавление узлов
    ASSERT_FALSE(g.addNode(n1).has_value(), "Add node 1 should succeed");
    ASSERT_FALSE(g.addNode(n2).has_value(), "Add node 2 should succeed");
    ASSERT_TRUE(g.addNode(n1).has_value(), "Add duplicate node should fail");
    ASSERT_EQ(g.getNodeCount(), 2, "Node count should be 2");

    // Ребра
    Edge e1(id1, id2, 10.0, 100.0);
    ASSERT_FALSE(g.addEdge(e1).has_value(), "Add edge should succeed");
    ASSERT_TRUE(g.addEdge(e1).has_value(), "Add duplicate edge should fail");

    Edge eInvalid(id1, id3, 5.0, 50.0); // id3 не существует
    ASSERT_TRUE(g.addEdge(eInvalid).has_value(), "Add edge to non-existent node should fail");

    // Соседи
    auto neighbors = g.getNeighbors(id1);
    ASSERT_EQ(neighbors.GetLength(), 1, "Node 1 should have 1 neighbor");

    // Удаление узла (должно удалить и ребра)
    ASSERT_FALSE(g.removeNode(id2).has_value(), "Remove node should succeed");
    ASSERT_EQ(g.getNodeCount(), 1, "Node count should be 1 after removal");
    ASSERT_EQ(g.getEdgeCount(), 0, "Edge count should be 0 after removing node");
}

void testDijkstra() {
    std::cout << "--- Testing Dijkstra ---\n";
    Graph g(true);
    GraphGenerator gen(123);
    g = gen.generateRandomGraph(5, 0.5, true, true); // Граф с пробками

    auto nodes = g.getAllNodes();
    GUID start = nodes[0]->getId();
    GUID end = nodes[4]->getId();

    // 1. Путь существует
    auto path = GraphAlgorithms::dijkstra(g, start, end, 0.0);
    if (path.has_value()) {
        ASSERT_TRUE(path->path.GetLength() > 1, "Path length should be > 1");
    }

    // 2. Путь не существует (изолированный узел)
    Graph gEmpty(true);
    gEmpty.addNode(Node(start, "A", NodeType::Depot));
    gEmpty.addNode(Node(end, "B", NodeType::Client));
    auto pathEmpty = GraphAlgorithms::dijkstra(gEmpty, start, end, 0.0);
    ASSERT_FALSE(pathEmpty.has_value(), "Dijkstra should return nullopt on disconnected graph");

    // 3. Пробки (Time-dependent): время в 9 утра должно быть больше, чем в 12 дня
    Graph gTraffic(true);
    GUID t1, t2;
    gTraffic.addNode(Node(t1, "A", NodeType::Depot));
    gTraffic.addNode(Node(t2, "B", NodeType::Client));

    // Лямбда: если время 8-10, то время в пути 30, иначе 10
    auto timeFunc = [](double t) { return (t >= 8.0 && t <= 10.0) ? 30.0 : 10.0; };
    gTraffic.addEdge(Edge(t1, t2, timeFunc, 0.0));

    auto pathMorning = GraphAlgorithms::dijkstra(gTraffic, t1, t2, 9.0);
    auto pathNoon = GraphAlgorithms::dijkstra(gTraffic, t1, t2, 12.0);

    ASSERT_EQ(pathMorning->totalTime, 30.0, "Morning time should be 30");
    ASSERT_EQ(pathNoon->totalTime, 10.0, "Noon time should be 10");
}

void testComponentsAndCycles() {
    std::cout << "--- Testing Components & Cycles ---\n";
    GraphGenerator gen(42);

    // 1. Компоненты связности
    Graph g = gen.generateRandomGraph(10, 0.05, false); // Очень разреженный
    auto components = GraphAlgorithms::getConnectedComponents(g);
    ASSERT_TRUE(components.GetLength() > 1, "Should have multiple components");

    // 2. SCC (Тарьян)
    Graph gSCC(true);
    GUID a, b, c;
    gSCC.addNode(Node(a, "A", NodeType::Crossing));
    gSCC.addNode(Node(b, "B", NodeType::Crossing));
    gSCC.addNode(Node(c, "C", NodeType::Crossing));
    gSCC.addEdge(Edge(a, b, 1, 1)); // A -> B
    gSCC.addEdge(Edge(b, a, 1, 1)); // B -> A (Цикл)
    gSCC.addEdge(Edge(b, c, 1, 1)); // B -> C
    gSCC.addEdge(Edge(c, b, 1, 1)); // C -> B (Цикл)

    auto scc = GraphAlgorithms::tarjanSCC(gSCC);
    ASSERT_EQ(scc.GetLength(), 1, "All nodes should be in one SCC");
    ASSERT_EQ(scc[0].GetLength(), 3, "SCC should contain 3 nodes");

    // 3. Топосортировка (Ошибка: цикл)
    Graph gCycle(true);
    GUID x, y;
    gCycle.addNode(Node(x, "X", NodeType::Crossing));
    gCycle.addNode(Node(y, "Y", NodeType::Crossing));
    gCycle.addEdge(Edge(x, y, 1, 1));
    gCycle.addEdge(Edge(y, x, 1, 1)); // Цикл

    auto topo = GraphAlgorithms::topologicalSort(gCycle);
    ASSERT_FALSE(topo.has_value(), "Toposort should fail on graph with cycle");

    // 4. Топосортировка (Ошибка: неориентированный)
    Graph undirected(false);
    ASSERT_FALSE(GraphAlgorithms::topologicalSort(undirected).has_value(), "Toposort should fail on undirected graph");
}

void testMST() {
    std::cout << "--- Testing MST (Kruskal) ---\n";
    Graph g(false); // Неориентированный
    GUID a, b, c;
    g.addNode(Node(a, "A", NodeType::Crossing));
    g.addNode(Node(b, "B", NodeType::Crossing));
    g.addNode(Node(c, "C", NodeType::Crossing));

    g.addEdge(Edge(a, b, 10.0, 1));
    g.addEdge(Edge(b, c, 5.0, 1));
    g.addEdge(Edge(a, c, 20.0, 1));

    auto mst = GraphAlgorithms::kruskalMST(g);
    ASSERT_TRUE(mst.has_value(), "MST should exist");
    ASSERT_EQ(mst->GetLength(), 2, "MST should have 2 edges"); // N - 1


    double totalWeight = 0;
    for (int i = 0; i < mst->GetLength(); ++i) {
        totalWeight += (*mst)[i].getTime(0);
    }
    ASSERT_EQ(totalWeight, 15.0, "MST total weight should be 15");


    Graph gDisconnected(false);
    gDisconnected.addNode(Node(a, "A", NodeType::Crossing));
    gDisconnected.addNode(Node(b, "B", NodeType::Crossing));
    ASSERT_FALSE(GraphAlgorithms::kruskalMST(gDisconnected).has_value(), "MST should fail on disconnected graph");
}

void runAllTests() {
    testGraphStructure();
    testDijkstra();
    testComponentsAndCycles();
    testMST();

    std::cout << "\n======================\n";
    std::cout << "PASSED: " << testsPassed << "\n";
    std::cout << "FAILED: " << testsFailed << "\n";
    std::cout << "======================\n";
}
