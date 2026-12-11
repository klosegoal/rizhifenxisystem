#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "log.h"
#include "hash.h"
#include "sorter.h"

class Analyzer {
public:
    // 统计各 IP 访问次数并导出 Top-K
    static void rankByIP(const std::vector<std::pair<std::string, int>>& items,
                         int topK, const std::string& outPath) {
        std::vector<std::pair<std::string, int>> a = items;
        quickSort(a, 0, static_cast<int>(a.size()) - 1);
        std::ofstream out(outPath);
        int k = std::min(topK, static_cast<int>(a.size()));
        for (int i = 0; i < k; ++i) {
            std::cout << "No." << (i + 1) << "  " << a[i].first
                      << "  visits=" << a[i].second << "\n";
            out << a[i].first << "," << a[i].second << "\n";
        }
    }

    // 登录失败次数超阈值的 IP 判定为可疑并导出
    static void detectSuspicious(const std::vector<LogEntry>& logs,
                                 int threshold, const std::string& outPath) {
        ChainedHash failHash(64);
        for (int i = 0; i < static_cast<int>(logs.size()); ++i) {
            if (logs[i].event == "LOGIN_FAIL") failHash.insert(logs[i].ip, i);
        }
        std::ofstream out(outPath);
        auto items = failHash.items();
        for (const auto& kv : items) {
            if (kv.second >= threshold) {
                std::cout << "[SUSPICIOUS] " << kv.first
                          << " fails=" << kv.second << "\n";
                out << kv.first << "," << kv.second << "\n";
            }
        }
    }
};
