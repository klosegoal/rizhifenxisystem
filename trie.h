#pragma once
#include <string>
#include <vector>
#include <utility>

struct TrieNode {
    TrieNode* child[128];
    bool isEnd;
    std::string word;
    TrieNode() : isEnd(false) {
        for (int i = 0; i < 128; ++i) child[i] = nullptr;
    }
};

class Trie {
private:
    TrieNode* root;
public:
    Trie() { root = new TrieNode(); }
    ~Trie() { clear(root); }
    static void clear(TrieNode* p) {
        if (!p) return;
        for (int i = 0; i < 128; ++i) clear(p->child[i]);
        delete p;
    }
    void insert(const std::string& word) {
        TrieNode* p = root;
        for (unsigned char c : word) {
            if (!p->child[c]) p->child[c] = new TrieNode();
            p = p->child[c];
        }
        p->isEnd = true;
        p->word = word;
    }
    // 扫描文本，返回所有命中 (起始位置, 关键词)
    void searchAll(const std::string& text,
                   std::vector<std::pair<int, std::string>>& hits) const {
        int n = static_cast<int>(text.size());
        for (int i = 0; i < n; ++i) {
            TrieNode* p = root;
            for (int j = i; j < n; ++j) {
                unsigned char c = text[j];
                if (!p->child[c]) break;
                p = p->child[c];
                if (p->isEnd) hits.push_back({i, p->word});
            }
        }
    }
};
