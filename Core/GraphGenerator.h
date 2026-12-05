#ifndef GRAPHGENERATOR_H
#define GRAPHGENERATOR_H

#include <random>
#include <string>
#include <vector>
#include "Graph.h"
#include "Entities.h"

using GuiGraph = Graph<NodeData, RoadAttributes>;

class GraphGenerator {
private:
    std::mt19937 rng_;

public:
    explicit GraphGenerator(unsigned int seed = std::random_device{}()) : rng_(seed) {}

    GuiGraph generateRandomGraph(int nodeCount, double density,
                                 bool isDirected, bool useTimeDependent = false) {
        GuiGraph graph(isDirected);
        std::vector<GUID> nodeIds;
        std::uniform_int_distribution<int> typeDist(0, 2);

        for (int i = 0; i < nodeCount; ++i) {
            NodeType type = static_cast<NodeType>(typeDist(rng_));
            auto res = graph.addNode(NodeData("Node_" + std::to_string(i), type));
            if (res.has_value()) nodeIds.push_back(res.value());
        }

        std::uniform_real_distribution<double> timeDist(5.0, 60.0);
        std::uniform_real_distribution<double> costDist(10.0, 500.0);
        std::uniform_int_distribution<int> transferDist(0, 1);
        std::uniform_real_distribution<double> probDist(0.0, 1.0);
        std::uniform_real_distribution<double> rushProb(0.0, 1.0);

        for (int i = 0; i < nodeCount; ++i) {
            for (int j = 0; j < nodeCount; ++j) {
                if (i == j) continue;
                if (!isDirected && i > j) continue;
                if (probDist(rng_) >= density) continue;

                double baseTime = timeDist(rng_);
                double cost = costDist(rng_);
                int transfers = transferDist(rng_);

                RoadAttributes attr;
                if (useTimeDependent && rushProb(rng_) < 0.3) {
                    attr = RoadAttributes(
                        [baseTime](double t) -> double {
                            if (t >= 8.0 && t <= 10.0) return baseTime * 2.5;
                            if (t >= 18.0 && t <= 20.0) return baseTime * 2.0;
                            return baseTime;
                        }, cost, transfers);
                } else {
                    attr = RoadAttributes(baseTime, cost, transfers);
                }
                graph.addEdge(nodeIds[i], nodeIds[j], attr);
            }
        }
        return graph;
    }

    GuiGraph generateDAG(int nodeCount, double density) {
        GuiGraph graph(true);
        std::vector<GUID> nodeIds;
        for (int i = 0; i < nodeCount; ++i) {
            auto res = graph.addNode(NodeData("Task_" + std::to_string(i), NodeType::Crossing));
            if (res.has_value()) nodeIds.push_back(res.value());
        }
        std::uniform_real_distribution<double> probDist(0.0, 1.0);
        std::uniform_real_distribution<double> timeDist(1.0, 10.0);
        for (int i = 0; i < nodeCount; ++i) {
            for (int j = i + 1; j < nodeCount; ++j) {
                if (probDist(rng_) < density) {
                    graph.addEdge(nodeIds[i], nodeIds[j],
                                  RoadAttributes(timeDist(rng_), 0.0, 0));
                }
            }
        }
        return graph;
    }
};

#endif // GRAPHGENERATOR_H
