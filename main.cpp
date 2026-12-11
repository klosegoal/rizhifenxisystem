#include <iostream>
#include <string>
#include <vector>
#include "log.h"
#include "hash.h"
#include "matcher.h"
#include "trie.h"
#include "sorter.h"
#include "analyzer.h"
#include "experiment.h"

void menu() {
    std::cout << "\n===== 安全日志分析系统 =====\n"
              << "1. 生成日志数据\n"
              << "2. 构建索引并查询指定 IP\n"
              << "3. 关键词检索（BF / KMP）\n"
              << "4. Trie 多关键词检索\n"
              << "5. 访问频次 Top-K 与异常检测\n"
              << "6. 性能实验\n"
              << "0. 退出\n"
              << "请选择：";
}

int main() {
    std::vector<LogEntry> logs;
    while (true) {
        menu();
        int op;
        if (!(std::cin >> op)) {
            std::cin.clear();
            std::cin.ignore(100000, '\n');
            std::cout << "输入无效，请输入 0-6 的数字。\n";
            continue;
        }
        if (op == 0) break;
        switch (op) {
        case 1: {
            int n = 0;
            std::string mode;
            std::cout << "请输入日志条数(例如 10000)：";
            if (!(std::cin >> n) || n <= 0) {
                std::cin.clear();
                std::cin.ignore(100000, '\n');
                std::cout << "输入无效，条数必须是正整数，已取消。\n";
                break;
            }
            std::cout << "请输入分布模式 uniform/hotspot/collision：";
            std::cin >> mode;
            if (mode != "uniform" && mode != "hotspot" && mode != "collision") {
                std::cout << "模式无效，已按 uniform 处理。\n";
                mode = "uniform";
            }
            logs = LogGenerator::generate(n, mode);
            LogGenerator::save(logs, "logs.txt");
            std::cout << "已生成 " << logs.size() << " 条日志\n";
            break;
        }
        case 2: {
            std::string ip;
            std::cout << "输入 IP：";
            std::cin >> ip;
            OpenAddressHash h(64);
            for (int i = 0; i < static_cast<int>(logs.size()); ++i)
                h.insert(logs[i].ip, i);
            int value, probes;
            if (h.find(ip, value, probes))
                std::cout << "访问次数=" << value
                          << ", 探测次数=" << probes << "\n";
            else
                std::cout << "未找到该 IP\n";
            break;
        }
        case 3: {
            std::string kw;
            int choice;
            std::cout << "输入关键词与算法(0=BF,1=KMP)：";
            std::cin >> kw >> choice;
            long long cmp = 0;
            std::vector<int> idx;
            int hits = Matcher::searchLogs(logs, kw, choice == 1, cmp, idx);
            std::cout << "命中=" << hits << ", 比较次数=" << cmp << "\n";
            break;
        }
        case 4: {
            Trie trie;
            trie.insert("LOGIN_FAIL");
            trie.insert("ACCESS_DENY");
            trie.insert("password");
            std::vector<std::pair<int, std::string>> hits;
            for (int i = 0; i < static_cast<int>(logs.size()); ++i)
                trie.searchAll(logs[i].serialize(), hits);
            std::cout << "多关键词命中总数=" << hits.size() << "\n";
            break;
        }
        case 5: {
            OpenAddressHash h(64);
            for (int i = 0; i < static_cast<int>(logs.size()); ++i)
                h.insert(logs[i].ip, i);
            Analyzer::rankByIP(h.items(), 10, "topk.txt");
            Analyzer::detectSuspicious(logs, 5, "suspicious.txt");
            break;
        }
        case 6: {
            Experiment::runAll("experiment.csv");
            std::cout << "实验数据已写入 experiment.csv\n";
            break;
        }
        }
    }
    return 0;
}
