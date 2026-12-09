#pragma once
#include <vector>
#include <string>
#include "log.h"

class OpenAddressHash {
private:
    struct Node {
        std::string key;
        int value;
        int logIndex;
        bool used;
        bool deleted;
        Node() : value(0), logIndex(-1), used(false), deleted(false) {}
    };
    std::vector<Node> table;
    int capacity, count, usedSlots;
    long long collisions;

    int hash(const std::string& key) const {
        unsigned long h = 0;
        for (unsigned char c : key) h = (h * 131 + c) % capacity;
        return static_cast<int>(h);
    }
    void rehash(int newCap) {
        std::vector<Node> old = table;
        table.assign(newCap, Node());
        capacity = newCap;
        count = 0;
        usedSlots = 0;
        for (const auto& nd : old) {
            if (nd.used && !nd.deleted) insertRaw(nd.key, nd.value, nd.logIndex);
        }
    }
    void insertRaw(const std::string& key, int value, int logIdx) {
        int pos = hash(key);
        for (int i = 0; i < capacity; ++i) {
            int idx = (pos + i) % capacity;
            if (!table[idx].used || table[idx].deleted) {
                table[idx].key = key;
                table[idx].value = value;
                table[idx].logIndex = logIdx;
                table[idx].used = true;
                table[idx].deleted = false;
                ++count;
                ++usedSlots;
                return;
            }
            if (table[idx].key == key) {
                table[idx].value += value;
                return;
            }
            ++collisions;
        }
    }
public:
    explicit OpenAddressHash(int cap = 16)
        : capacity(cap), count(0), usedSlots(0), collisions(0) {
        table.resize(capacity);
    }
    void insert(const std::string& key, int logIdx) {
        if (static_cast<double>(usedSlots + 1) / capacity > 0.75)
            rehash(capacity * 2);
        insertRaw(key, 1, logIdx);
    }
    bool find(const std::string& key, int& value, int& probes) const {
        int pos = hash(key);
        probes = 0;
        for (int i = 0; i < capacity; ++i) {
            int idx = (pos + i) % capacity;
            ++probes;
            if (!table[idx].used) return false;
            if (!table[idx].deleted && table[idx].key == key) {
                value = table[idx].value;
                return true;
            }
        }
        return false;
    }
    bool erase(const std::string& key) {
        int pos = hash(key);
        for (int i = 0; i < capacity; ++i) {
            int idx = (pos + i) % capacity;
            if (!table[idx].used) return false;
            if (!table[idx].deleted && table[idx].key == key) {
                table[idx].deleted = true;
                --count;
                return true;
            }
        }
        return false;
    }
    std::vector<std::pair<std::string, int>> items() const {
        std::vector<std::pair<std::string, int>> res;
        for (const auto& nd : table)
            if (nd.used && !nd.deleted) res.push_back({nd.key, nd.value});
        return res;
    }
    long long getCollisions() const { return collisions; }
    double loadFactor() const { return static_cast<double>(count) / capacity; }
    int capacityOf() const { return capacity; }
};

class ChainedHash {
private:
    struct Node {
        std::string key;
        int value;
        int logIndex;
        Node* next;
        Node(const std::string& k, int idx)
            : key(k), value(1), logIndex(idx), next(nullptr) {}
    };
    std::vector<Node*> buckets;
    int capacity, count;
    long long collisions;

    int hash(const std::string& key) const {
        unsigned long h = 0;
        for (unsigned char c : key) h = (h * 131 + c) % capacity;
        return static_cast<int>(h);
    }
    void rehash(int newCap) {
        std::vector<Node*> old = buckets;
        buckets.assign(newCap, nullptr);
        capacity = newCap;
        count = 0;
        collisions = 0;
        for (Node* head : old) {
            Node* p = head;
            while (p) {
                Node* next = p->next;
                insertRaw(p->key, p->logIndex);
                p = next;
            }
            // 释放旧链表结点
            Node* q = head;
            while (q) { Node* nxt = q->next; delete q; q = nxt; }
        }
    }
    void insertRaw(const std::string& key, int logIdx) {
        int pos = hash(key);
        Node* p = buckets[pos];
        while (p) {
            if (p->key == key) { ++p->value; return; }
            p = p->next;
            ++collisions;
        }
        Node* nd = new Node(key, logIdx);
        nd->next = buckets[pos];
        buckets[pos] = nd;
        ++count;
    }
public:
    explicit ChainedHash(int cap = 16) : capacity(cap), count(0), collisions(0) {
        buckets.resize(capacity, nullptr);
    }
    ~ChainedHash() {
        for (Node* head : buckets) {
            Node* p = head;
            while (p) { Node* next = p->next; delete p; p = next; }
        }
    }
    void insert(const std::string& key, int logIdx) {
        if (static_cast<double>(count + 1) / capacity > 0.75)
            rehash(capacity * 2);
        insertRaw(key, logIdx);
    }
    bool find(const std::string& key, int& value, int& probes) const {
        int pos = hash(key);
        probes = 0;
        Node* p = buckets[pos];
        while (p) {
            ++probes;
            if (p->key == key) { value = p->value; return true; }
            p = p->next;
        }
        return false;
    }
    bool erase(const std::string& key) {
        int pos = hash(key);
        Node *p = buckets[pos], *prev = nullptr;
        while (p) {
            if (p->key == key) {
                if (prev) prev->next = p->next;
                else buckets[pos] = p->next;
                delete p;
                --count;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }
    std::vector<std::pair<std::string, int>> items() const {
        std::vector<std::pair<std::string, int>> res;
        for (Node* head : buckets) {
            Node* p = head;
            while (p) { res.push_back({p->key, p->value}); p = p->next; }
        }
        return res;
    }
    long long getCollisions() const { return collisions; }
    double loadFactor() const { return static_cast<double>(count) / capacity; }
};
