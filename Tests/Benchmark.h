#include <iostream>
#include <chrono>
#include <fstream>
#include <cmath>
#include <vector>
#include "Core/GraphGenerator.h"
#include "Algorithms/GraphAlgorithms.h"

void runBenchmark() {
    std::cout << "--- Starting Benchmark ---\n";
    std::ofstream csv("benchmark_results.csv");
    csv << "Nodes,Edges,Dijkstra_ms,Toposort_ms,Components_ms\n";

    GraphGenerator gen(42);
    std::vector<int> sizes = {100, 200, 400, 800, 1600}; // Удваиваем размер

    std::vector<double> dijkstraTimes;
    std::vector<double> toposortTimes;
    std::vector<double> componentsTimes;

    for (int N : sizes) {
        // Генерируем граф с плотностью 0.01 (разреженный, как реальный город)
        Graph city = gen.generateRandomGraph(N, 0.01, true, false);
        auto nodes = city.getAllNodes();
        GUID start = nodes[0]->getId();
        GUID end = nodes[N-1]->getId();
        int E = city.getEdgeCount();

        // 1. Замер Дейкстры (O(E log V))
        auto startD = std::chrono::high_resolution_clock::now();
        GraphAlgorithms::dijkstra(city, start, end, 0.0);
        auto endD = std::chrono::high_resolution_clock::now();
        double dTime = std::chrono::duration<double, std::milli>(endD - startD).count();
        dijkstraTimes.push_back(dTime);

        // 2. Замер Топосортировки (O(V + E))
        // Чтобы не было ошибки цикла, генерируем DAG
        Graph dag = gen.generateDAG(N, 0.01);
        auto startT = std::chrono::high_resolution_clock::now();
        GraphAlgorithms::topologicalSort(dag);
        auto endT = std::chrono::high_resolution_clock::now();
        double tTime = std::chrono::duration<double, std::milli>(endT - startT).count();
        toposortTimes.push_back(tTime);

        // 3. Замер Компонент связности (O(V + E))
        Graph undirectedCity = gen.generateRandomGraph(N, 0.01, false, false);
        auto startC = std::chrono::high_resolution_clock::now();
        GraphAlgorithms::getConnectedComponents(undirectedCity);
        auto endC = std::chrono::high_resolution_clock::now();
        double cTime = std::chrono::duration<double, std::milli>(endC - startC).count();
        componentsTimes.push_back(cTime);

        // Запись в CSV
        csv << N << "," << E << "," << dTime << "," << tTime << "," << cTime << "\n";
        std::cout << "N=" << N << " | E=" << E
                  << " | Dijkstra: " << dTime << " ms"
                  << " | Topo: " << tTime << " ms"
                  << " | Comps: " << cTime << " ms\n";
    }
    csv.close();

    // === ПРОВЕРКА АСИМПТОТИКИ ===
    std::cout << "\n--- Checking Asymptotics ---\n";

    // Дейкстра: Ожидаем O(E log V). При удвоении N, E тоже удваивается.
    // Время должно вырасти примерно в 2 * (log(2N)/log(N)) раз.
    // Для N=100 -> N=200: log2(200)/log2(100) ≈ 7.64/6.64 ≈ 1.15.
    // Теоретический рост ≈ 2 * 1.15 = 2.3
    double empiricalRatio = dijkstraTimes[1] / dijkstraTimes[0];
    std::cout << "Dijkstra growth factor (N=100 -> 200): " << empiricalRatio << "\n";
    if (empiricalRatio > 1.5 && empiricalRatio < 3.5) {
        std::cout << "[OK] Dijkstra time complexity is close to O(E log V)\n";
    } else {
        std::cout << "[WARNING] Dijkstra time complexity deviates from theory!\n";
    }

    // Компоненты и Топосортировка: Ожидаем O(V + E) -> линейный рост.
    // При удвоении N и E, время должно вырасти примерно в 2 раза.
    double linearRatioTopo = toposortTimes[1] / toposortTimes[0];
    double linearRatioComp = componentsTimes[1] / componentsTimes[0];
    std::cout << "Toposort growth factor: " << linearRatioTopo << "\n";
    std::cout << "Components growth factor: " << linearRatioComp << "\n";

    if (linearRatioTopo > 1.5 && linearRatioTopo < 3.0) {
        std::cout << "[OK] Toposort time complexity is close to O(V + E)\n";
    }
    if (linearRatioComp > 1.5 && linearRatioComp < 3.0) {
        std::cout << "[OK] Components time complexity is close to O(V + E)\n";
    }
}
