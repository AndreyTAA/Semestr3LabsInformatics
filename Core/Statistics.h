#ifndef STATISTICS_H
#define STATISTICS_H

#include <algorithm>
#include <cmath>
// подумать над расширяемостью не привязке к базовым статистикам добавить поддержку метрик композитной статистики
// Дополнительно разбить по папкам DataStructures
#include <string>
#include <sstream>
#include "DataStructures/ShrdPtr.h"

class IStatistics {
public:
    virtual ~IStatistics() = default;
    virtual std::string getName() const = 0;
    virtual std::string computeAsString() const = 0;
};

template<typename F, typename T>
class Statistics : public IStatistics {
    std::string name_;
    T computed_;
public:
    Statistics(std::string name, T computed)
        : name_(std::move(name)), computed_(std::move(computed)) {}

    std::string getName() const override { return name_; }

    std::string computeAsString() const override {
        std::ostringstream oss;
        oss << computed_;
        return oss.str();
    }

    T getValue() const { return computed_; }
};

#endif // STATISTICS_H
