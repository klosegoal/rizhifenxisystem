#pragma once
#include <string>
#include <vector>
#include <utility>
#include "log.h"

class Matcher {
public:
    // BF 算法：返回匹配次数，cmp 输出字符比较次数
    static int bfSearch(const std::string& text, const std::string& pat,
                        long long& cmp) {
        cmp = 0;
        int n = static_cast<int>(text.size());
        int m = static_cast<int>(pat.size());
        int count = 0;
        if (m == 0 || n < m) return 0;
        for (int i = 0; i <= n - m; ++i) {
            int j = 0;
            while (j < m) {
                ++cmp;
                if (text[i + j] == pat[j]) ++j;
                else break;
            }
            if (j == m) ++count;
        }
        return count;
    }

    static void buildNext(const std::string& pat, std::vector<int>& next) {
        int m = static_cast<int>(pat.size());
        next.assign(m + 1, 0);
        next[0] = -1;
        int i = 0, j = -1;
        while (i < m) {
            if (j == -1 || pat[i] == pat[j]) {
                ++i; ++j;
                next[i] = j;
            } else {
                j = next[j];
            }
        }
    }

    // KMP 算法：返回匹配次数，cmp 输出字符比较次数
    static int kmpSearch(const std::string& text, const std::string& pat,
                         long long& cmp) {
        cmp = 0;
        std::vector<int> next;
        buildNext(pat, next);
        int n = static_cast<int>(text.size());
        int m = static_cast<int>(pat.size());
        int i = 0, j = 0, count = 0;
        while (i < n) {
            if (j == -1) { ++i; ++j; continue; }
            ++cmp;
            if (text[i] == pat[j]) {
                ++i; ++j;
            } else {
                j = next[j];
            }
            if (j == m) {
                ++count;
                j = next[j];
            }
        }
        return count;
    }

    static int searchLogs(const std::vector<LogEntry>& logs,
                          const std::string& keyword, bool useKMP,
                          long long& cmp, std::vector<int>& matchedIdx) {
        int total = 0;
        for (int i = 0; i < static_cast<int>(logs.size()); ++i) {
            long long c = 0;
            std::string line = logs[i].serialize();
            int hit = useKMP ? kmpSearch(line, keyword, c)
                             : bfSearch(line, keyword, c);
            cmp += c;
            if (hit > 0) { matchedIdx.push_back(i); total += hit; }
        }
        return total;
    }
};
