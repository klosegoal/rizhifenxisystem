#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <iostream>

struct LogEntry {
    std::string time, ip, user, event, content;

    std::string serialize() const {
        return time + "|" + ip + "|" + user + "|" + event + "|" + content;
    }
    static LogEntry deserialize(const std::string& line) {
        LogEntry e;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos ||
            p3 == std::string::npos || p4 == std::string::npos)
            return e;
        e.time    = line.substr(0, p1);
        e.ip      = line.substr(p1 + 1, p2 - p1 - 1);
        e.user    = line.substr(p2 + 1, p3 - p2 - 1);
        e.event   = line.substr(p3 + 1, p4 - p3 - 1);
        e.content = line.substr(p4 + 1);
        return e;
    }
};

// 支持三种分布：uniform（均匀IP）、hotspot（少量IP高频）、collision（大量关键字冲突）
class LogGenerator {
public:
    static std::vector<LogEntry> generate(int n, const std::string& mode,
                                          int ipPool = 1000) {
        std::vector<LogEntry> logs;
        logs.reserve(n);
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        const char* events[] = {"LOGIN_OK", "LOGIN_FAIL", "ACCESS_OK", "ACCESS_DENY"};
        for (int i = 0; i < n; ++i) {
            LogEntry e;
            int ipId;
            if (mode == "hotspot") {
                ipId = (std::rand() % 100 < 80) ? (std::rand() % 5)
                                                : (std::rand() % ipPool);
            } else if (mode == "collision") {
                // 关键字高位相似，制造散列冲突
                ipId = (std::rand() % 3) * ipPool + (std::rand() % 10);
            } else {
                ipId = std::rand() % ipPool;
            }
            e.ip = "192.168." + std::to_string((ipId / 256) % 256) + "."
                              + std::to_string(ipId % 256);
            e.user = "user" + std::to_string(std::rand() % 500);
            e.event = events[std::rand() % 4];
            e.time = "2026-12-07 09:30:12";
            e.content = std::string(e.event == "LOGIN_FAIL"
                                    ? "password error from " : "request from ")
                      + e.ip;
            logs.push_back(e);
        }
        return logs;
    }

    static bool save(const std::vector<LogEntry>& logs, const std::string& path) {
        std::ofstream out(path);
        if (!out) return false;
        for (const auto& e : logs) out << e.serialize() << "\n";
        return true;
    }

    static std::vector<LogEntry> load(const std::string& path) {
        std::vector<LogEntry> logs;
        std::ifstream in(path);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty()) logs.push_back(LogEntry::deserialize(line));
        }
        return logs;
    }
};
