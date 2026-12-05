#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <functional>
#include <chrono>
#include <fstream>
#include <charconv>
#include <filesystem>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include "DataStructures/AVLTree.h"
#include "DataStructures/HashTable.h"

struct FileBenchmarkResult {
    double avlTimeMs = 0;
    double hashTimeMs = 0;
    long long rowsProcessed = 0;
    long long fileSizeBytes = 0;
};

struct Checkpoint {
    long long n = 0;
    double avlCumulativeMs = 0;
    double hashCumulativeMs = 0;
};

struct AsymptoticResult {
    std::vector<Checkpoint> checkpoints;
    long long fileSizeBytes = 0;
    long long totalRowsProcessed = 0;
};

class FileBenchmark {
public:
    using ProgressCallback = std::function<void(double progress, long long rows)>;


    static FileBenchmarkResult run(const std::string& filepath,
                                   ProgressCallback onProgress = nullptr) {
        FileBenchmarkResult result;

        if (!std::filesystem::exists(filepath))
            throw std::runtime_error("Файл не существует: " + filepath);
        result.fileSizeBytes = (long long)std::filesystem::file_size(filepath);
        if (result.fileSizeBytes == 0) throw std::runtime_error("Файл пуст");

        if (onProgress) onProgress(0.0, 0);


        {
            AVLTree<int, std::string> tree;
            long long rows = 0;
            result.avlTimeMs = timeInsert(filepath, tree, result.fileSizeBytes,
                                          rows, onProgress, 0.0, 0.5);
            result.rowsProcessed = rows;
        }


        {
            HashTable<int, std::string> hash;
            long long rows = 0;
            result.hashTimeMs = timeInsert(filepath, hash, result.fileSizeBytes,
                                           rows, onProgress, 0.5, 1.0);
        }

        if (onProgress) onProgress(1.0, result.rowsProcessed);
        return result;
    }


    static AsymptoticResult runAsymptotic(
        const std::string& filepath,
        const std::vector<long long>& checkpointNs,
        ProgressCallback onProgress = nullptr)
    {
        AsymptoticResult result;

        if (!std::filesystem::exists(filepath))
            throw std::runtime_error("Файл не существует: " + filepath);
        result.fileSizeBytes = (long long)std::filesystem::file_size(filepath);
        if (result.fileSizeBytes == 0) throw std::runtime_error("Файл пуст");

        if (onProgress) onProgress(0.0, 0);

        std::vector<long long> avlNs, hashNs;
        std::vector<double> avlMs, hashMs;


        {
            AVLTree<int, std::string> tree;
            timeInsertCheckpoints(filepath, tree, result.fileSizeBytes,
                                  checkpointNs, avlNs, avlMs, onProgress, 0.0, 0.5);
        }


        {
            HashTable<int, std::string> hash;
            timeInsertCheckpoints(filepath, hash, result.fileSizeBytes,
                                  checkpointNs, hashNs, hashMs, onProgress, 0.5, 1.0);
        }


        size_t count = std::min(avlNs.size(), hashNs.size());
        for (size_t i = 0; i < count; ++i) {
            Checkpoint cp;
            cp.n = avlNs[i];
            cp.avlCumulativeMs = avlMs[i];
            cp.hashCumulativeMs = hashMs[i];
            result.checkpoints.push_back(cp);
        }
        result.totalRowsProcessed = avlNs.empty() ? 0 : avlNs.back();

        if (onProgress) onProgress(1.0, result.totalRowsProcessed);
        return result;
    }

private:

    template<typename Container>
    static double timeInsert(const std::string& filepath, Container& container,
                             long long fileSize, long long& rowsProcessed,
                             ProgressCallback onProgress,
                             double startPct, double endPct) {
        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл");

        rowsProcessed = 0;
        int lastPct = -1;
        auto start = std::chrono::high_resolution_clock::now();

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            const char* b = line.data();
            const char* e = line.data() + line.size();

            int key;
            auto r1 = std::from_chars(b, e, key);
            if (r1.ec != std::errc()) continue;

            const char* p = r1.ptr;
            while (p < e && *p != ',') ++p;
            if (p >= e) continue;
            ++p;

            const char* vs = p;
            const char* ve = e;
            while (vs < ve && (*vs == ' ' || *vs == '\t' || *vs == '"')) ++vs;
            while (ve > vs && (ve[-1] == ' ' || ve[-1] == '\t' ||
                               ve[-1] == '"' || ve[-1] == '\r')) --ve;
            std::string value(vs, ve);

            container.add(key, value);
            ++rowsProcessed;

            if (onProgress && (rowsProcessed % 100000) == 0) {
                std::streampos pos = file.tellg();
                double localPct = (fileSize > 0) ? (double)pos / fileSize : 0;
                int pct = (int)((startPct + (endPct - startPct) * localPct) * 100);
                if (pct != lastPct) {
                    lastPct = pct;
                    onProgress(pct / 100.0, rowsProcessed);
                }
            }
        }

        auto stop = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(stop - start).count();
    }


    template<typename Container>
    static void timeInsertCheckpoints(
        const std::string& filepath, Container& container,
        long long fileSize,
        const std::vector<long long>& checkpointNs,
        std::vector<long long>& outNs,
        std::vector<double>& outMs,
        ProgressCallback onProgress,
        double startPct, double endPct)
    {
        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл");

        outNs.clear();
        outMs.clear();

        long long rows = 0;
        size_t cpIdx = 0;
        int lastPct = -1;
        auto start = std::chrono::high_resolution_clock::now();

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            const char* b = line.data();
            const char* e = line.data() + line.size();

            int key;
            auto r1 = std::from_chars(b, e, key);
            if (r1.ec != std::errc()) continue;

            const char* p = r1.ptr;
            while (p < e && *p != ',') ++p;
            if (p >= e) continue;
            ++p;

            const char* vs = p;
            const char* ve = e;
            while (vs < ve && (*vs == ' ' || *vs == '\t' || *vs == '"')) ++vs;
            while (ve > vs && (ve[-1] == ' ' || ve[-1] == '\t' ||
                               ve[-1] == '"' || ve[-1] == '\r')) --ve;
            std::string value(vs, ve);

            container.add(key, value);
            ++rows;


            if (cpIdx < checkpointNs.size() && rows == checkpointNs[cpIdx]) {
                auto now = std::chrono::high_resolution_clock::now();
                double ms = std::chrono::duration<double, std::milli>(now - start).count();
                outNs.push_back(rows);
                outMs.push_back(ms);
                ++cpIdx;
            }

            if (onProgress && (rows % 100000) == 0) {
                std::streampos pos = file.tellg();
                double localPct = (fileSize > 0) ? (double)pos / fileSize : 0;
                int pct = (int)((startPct + (endPct - startPct) * localPct) * 100);
                if (pct != lastPct) {
                    lastPct = pct;
                    onProgress(pct / 100.0, rows);
                }
            }
        }
    }
};

#endif // BENCHMARK_H
