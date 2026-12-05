#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include <string>
#include <functional>
#include <vector>
#include <sstream>
#include <cmath>
#include <type_traits>
#include "DataStructures/IDictionary.h"
#include "Statistics.h"
#include "DataStructures/ArraySequence.h"
#include "DataStructures/HashTable.h"
#include "DataStructures/ShrdPtr.h"

struct GroupStats {
    int count = 0;
    ArraySequence<ShrdPtr<IStatistics>> stats;
};

template<typename F, typename R>
class Histogram {
private:
    ArraySequence<F> data_;
    std::function<R(const F&)> metric_;
    ArraySequence<R> ranges_;// исправить на ArraySequence<R>
    ArraySequence<std::function<ShrdPtr<IStatistics>(const ArraySequence<F>&)>> metricFactories_;

    std::string makeKey(R value) const {
        if constexpr (std::is_arithmetic_v<R>) {
            int n = ranges_.GetLength();
            if (n == 0) return "out_of_range";
            if (value < ranges_.Get(0)) return "out_of_range";


            for (int i = 0; i < n - 1; ++i) {
                R lo = ranges_.Get(i);
                R hi = ranges_.Get(i + 1);
                if (value >= lo && value < hi) {
                    std::ostringstream oss;
                    oss << lo << "-" << hi;
                    return oss.str();
                }
            }

            std::ostringstream oss;
            oss << ranges_.Get(n - 1) << "+";
            return oss.str();
        } else {
            std::ostringstream oss;
            oss << value;
            return oss.str();
        }
    }

public:
    void setData(const ArraySequence<F>& data) { data_ = data; }
    void setMetric(std::function<R(const F&)> metric) { metric_ = metric; }
    void setRanges(ArraySequence<R> ranges) { ranges_ = ranges; }

    template<typename T>
    void addMetric(const std::string& name, std::function<T(const ArraySequence<F>&)> compute) {
        metricFactories_.Append([name, compute](const ArraySequence<F>& group) -> ShrdPtr<IStatistics> {
            T result = compute(group);
            return makeShrd<Statistics<F, T>>(name, result);
        });
    }

    bool build(IDictionary<std::string, GroupStats>* out, std::string& error) const {
        if (!out)      { error = "словарь не передан"; return false; } // optional, expected
        if (!metric_)  { error = "метрика не задана"; return false; }
        if (std::is_arithmetic_v<R>) {
            if (ranges_.GetLength() < 1) {
                error = "Не задана ни одна граница диапазонов";
                return false;
            }

            for (int i = 1; i < ranges_.GetLength(); ++i) {
                if (ranges_.Get(i) <= ranges_.Get(i - 1)) {
                    std::ostringstream oss;
                    oss << "Границы должны быть строго возрастающими: "
                        << ranges_.Get(i - 1) << " >= " << ranges_.Get(i);
                    error = oss.str();
                    return false;
                }
            }
        }


        HashTable<std::string, ArraySequence<F>> groups;
        for (int i = 0; i < data_.GetLength(); ++i) {
            F e = data_.Get(i);
            R value = metric_(e);
            std::string key = makeKey(value);
            if (!groups.containsKey(key)) {
                groups.add(key, ArraySequence<F>());
            }
            ArraySequence<F> arr = groups.get(key);
            arr.Append(e);
            groups.add(key, arr);
        }


        groups.forEach([&](const std::string& key, const ArraySequence<F>& group) {
            GroupStats gs;
            gs.count = group.GetLength();
            for (auto& factory : metricFactories_) {
                gs.stats.Append(factory(group));
            }
            out->add(key, gs);
        });

        return true;
    }
};

#endif
