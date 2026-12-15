#pragma once
#include <chrono>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include "log.h"
#include "hash.h"
#include "matcher.h"

class Experiment {
public:
    struct HashResult {
        std::string type;
        int scale;
        double load;
        long long collisions;
        double buildMs;
        double avgProbes;
    };

    static HashResult testHash(const std::vector<LogEntry>& logs,
                               const std::string& type, int initCap) {
        HashResult r;
        r.type = type;
        r.scale = static_cast<int>(logs.size());
        auto t0 = std::chrono::high_resolution_clock::now();
        if (type == "open") {
            OpenAddressHash h(initCap);
            for (int i = 0; i < static_cast<int>(logs.size()); ++i)
                h.insert(logs[i].ip, i);
            r.collisions = h.getCollisions();
            r.load = h.loadFactor();
            long long probes = 0, found = 0;
            for (int i = 0; i < static_cast<int>(logs.size()) && i < 1000; ++i) {
                int v, p;
                if (h.find(logs[i].ip, v, p)) { probes += p; ++found; }
            }
            r.avgProbes = found ? static_cast<double>(probes) / found : 0;
        } else {
            ChainedHash h(initCap);
            for (int i = 0; i < static_cast<int>(logs.size()); ++i)
                h.insert(logs[i].ip, i);
            r.collisions = h.getCollisions();
            r.load = h.loadFactor();
            long long probes = 0, found = 0;
            for (int i = 0; i < static_cast<int>(logs.size()) && i < 1000; ++i) {
                int v, p;
                if (h.find(logs[i].ip, v, p)) { probes += p; ++found; }
            }
            r.avgProbes = found ? static_cast<double>(probes) / found : 0;
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        r.buildMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
        return r;
    }

    static void testMatcher(const std::string& text, const std::string& pat) {
        long long c1 = 0, c2 = 0;
        Matcher::bfSearch(text, pat, c1);
        Matcher::kmpSearch(text, pat, c2);
        std::cout << "BF comparisons=" << c1
                  << ", KMP comparisons=" << c2 << "\n";
    }

    static void runAll(const std::string& outPath) {
        std::ofstream out(outPath);
        int scales[] = {10000, 50000, 100000};
        for (int n : scales) {
            auto logs = LogGenerator::generate(n, "uniform");
            for (const char* type : {"open", "chained"}) {
                auto r = testHash(logs, type, 16);
                out << r.type << "," << r.scale << "," << r.load << ","
                    << r.collisions << "," << r.buildMs << ","
                    << r.avgProbes << "\n";
            }
        }
    }
};
