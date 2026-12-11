#pragma once
#include <vector>
#include <utility>
#include <string>

int partition(std::vector<std::pair<std::string, int>>& a, int lo, int hi) {
    int pivot = a[hi].second;
    int i = lo - 1;
    for (int j = lo; j < hi; ++j) {
        if (a[j].second >= pivot) {
            ++i;
            std::swap(a[i], a[j]);
        }
    }
    std::swap(a[i + 1], a[hi]);
    return i + 1;
}

void quickSort(std::vector<std::pair<std::string, int>>& a, int lo, int hi) {
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quickSort(a, lo, p - 1);
        quickSort(a, p + 1, hi);
    }
}
