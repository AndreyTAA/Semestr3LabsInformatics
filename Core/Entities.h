#ifndef DOMAINTYPES_H
#define DOMAINTYPES_H

#include <string>
#include <functional>

enum class NodeType {
    Depot,
    Client,
    Crossing
};


struct NodeData {
    std::string name;
    NodeType type;

    NodeData() : name(""), type(NodeType::Crossing) {}
    NodeData(const std::string& n, NodeType t) : name(n), type(t) {}
};


struct RoadAttributes {
    double baseTime = 0.0;
    double cost = 0.0;
    int transfers = 0;
    std::function<double(double)> timeFunc;

    RoadAttributes() = default;
    RoadAttributes(double time, double c, int tr = 0)
        : baseTime(time), cost(c), transfers(tr) {}
    RoadAttributes(std::function<double(double)> tf, double c, int tr = 0)
        : baseTime(0.0), cost(c), transfers(tr), timeFunc(tf) {}

    double getTime(double currentTime = 0.0) const {
        if (timeFunc) return timeFunc(currentTime);
        return baseTime;
    }
    double getCost() const { return cost; }
    int getTransfers() const { return transfers; }
};

#endif // DOMAINTYPES_H
