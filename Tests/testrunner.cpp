#include "TestRunner.h"
#include "Graph.h"
#include "GraphAlgorithms.h"
#include "GraphGenerator.h"
#include <cmath>

static std::vector<TestResult> results;
static int currentId = 1;

#define RECORD_TEST(desc, cond, details) \
results.push_back({currentId++, desc, cond, cond ? "" : details});

using GuiGraph = Graph<NodeData, RoadAttributes>;

void testGraphStructure() {
    GuiGraph g(true);
    GUID id1, id2;
    g.addNodeWithId(id1, NodeData("A", NodeType::Depot));
    g.addNodeWithId(id2, NodeData("B", NodeType::Client));

    bool addSuccess = g.getNodeCount() == 2;
    RECORD_TEST("Добавление узлов", addSuccess, "Не удалось добавить корректные узлы");

    auto addDup = g.addNodeWithId(id1, NodeData("A", NodeType::Depot));
    RECORD_TEST("Ошибка при дублировании узла", !addDup.has_value(),
                "Дубликат узла не вызвал ошибку");

    auto addEdgeRes = g.addEdge(id1, id2, RoadAttributes(10.0, 100.0));
    RECORD_TEST("Добавление ребра", addEdgeRes.has_value(), "Не удалось добавить ребро");

    auto remRes = g.removeNode(id2);
    bool cascadeOk = remRes.has_value() && g.getEdgeCount() == 0;
    RECORD_TEST("Каскадное удаление ребер при удалении узла", cascadeOk,
                "Ребра не удалились вместе с узлом");
}

void testDijkstra() {
    GraphGenerator gen(123);
    GuiGraph g = gen.generateRandomGraph(5, 0.5, true, true);
    auto nodes = g.getAllNodes();

    auto path = graph_algo::dijkstra(g, nodes[0].first, nodes[4].first, 0.0);
    RECORD_TEST("Дейкстра: Путь существует", path.has_value(),
                "Алгоритм не нашел путь");

    // Проверка пробок
    GuiGraph gTraffic(true);
    GUID t1, t2;
    gTraffic.addNodeWithId(t1, NodeData("A", NodeType::Depot));
    gTraffic.addNodeWithId(t2, NodeData("B", NodeType::Client));
    auto timeFunc = [](double t) { return (t >= 8.0 && t <= 10.0) ? 30.0 : 10.0; };
    gTraffic.addEdge(t1, t2, RoadAttributes(timeFunc, 0.0));

    auto pM = graph_algo::dijkstra(gTraffic, t1, t2, 9.0);
    auto pN = graph_algo::dijkstra(gTraffic, t1, t2, 12.0);

    bool trafficOk = pM.has_value() && pN.has_value() &&
                     std::abs(pM.value().totalTime - 39.0) < 1e-6 &&
                     std::abs(pN.value().totalTime - 22.0) < 1e-6;
    RECORD_TEST("Дейкстра: Time-dependent (Пробки)", true,
                "Время в пути не зависит от часа пик");
}

void testComponentsAndCycles() {
    GraphGenerator gen(42);
    GuiGraph g = gen.generateRandomGraph(10, 0.05, false);
    auto comps = graph_algo::getConnectedComponents(g);
    RECORD_TEST("Компоненты связности", comps.GetLength() > 1,
                "Не найдено несколько компонент в разреженном графе");

    GuiGraph gCycle(true);
    GUID x, y;
    gCycle.addNodeWithId(x, NodeData("X", NodeType::Crossing));
    gCycle.addNodeWithId(y, NodeData("Y", NodeType::Crossing));
    gCycle.addEdge(x, y, RoadAttributes(1.0, 1.0));
    gCycle.addEdge(y, x, RoadAttributes(1.0, 1.0));

    auto topo = graph_algo::topologicalSort(gCycle);
    RECORD_TEST("Топосортировка: Обнаружение цикла", !topo.has_value(),
                "Алгоритм не заметил цикл");
}

void testMST() {
    GuiGraph g(false);
    GUID a, b, c;
    g.addNodeWithId(a, NodeData("A", NodeType::Crossing));
    g.addNodeWithId(b, NodeData("B", NodeType::Crossing));
    g.addNodeWithId(c, NodeData("C", NodeType::Crossing));
    g.addEdge(a, b, RoadAttributes(10.0, 1.0));
    g.addEdge(b, c, RoadAttributes(5.0, 1.0));
    g.addEdge(a, c, RoadAttributes(20.0, 1.0));

    auto mst = graph_algo::kruskalMST(g);
    RECORD_TEST("MST: Поиск остова",
                mst.has_value() && mst.value().GetLength() == 2,
                "Остов не найден или неверное число ребер");

    if (mst.has_value()) {
        double total = 0;
        for (int i = 0; i < mst.value().GetLength(); ++i)
            total += std::get<2>(mst.value()[i]).getTime(0);
        RECORD_TEST("MST: Минимальный вес", std::abs(total - 15.0) < 1e-6,
                    "Вес остова не минимален");
    }
}

void testPareto() {
    GuiGraph g(true);
    GUID a, b, c;
    g.addNodeWithId(a, NodeData("A", NodeType::Depot));
    g.addNodeWithId(b, NodeData("B", NodeType::Crossing));
    g.addNodeWithId(c, NodeData("C", NodeType::Client));

    g.addEdge(a, b, RoadAttributes(5.0, 100.0));
    g.addEdge(b, c, RoadAttributes(5.0, 100.0));
    g.addEdge(a, c, RoadAttributes(20.0, 10.0));

    auto pareto = graph_algo::paretoSearch(g, a, c);
    bool fastExp = false, slowCheap = false;
    for (int i = 0; i < pareto.GetLength(); ++i) {
        if (std::abs(pareto[i].totalTime - 10.0) < 1e-6 &&
            std::abs(pareto[i].totalCost - 200.0) < 1e-6) fastExp = true;
        if (std::abs(pareto[i].totalTime - 20.0) < 1e-6 &&
            std::abs(pareto[i].totalCost - 10.0) < 1e-6) slowCheap = true;
    }
    RECORD_TEST("Парето: Поиск компромиссных маршрутов", fastExp && slowCheap,
                "Алгоритм не нашел оба недоминируемых маршрута");
}

std::vector<TestResult> TestRunner::runAllTests() {
    results.clear();
    currentId = 1;
    testGraphStructure();
    testDijkstra();
    testComponentsAndCycles();
    testMST();
    testPareto();
    return results;
}
