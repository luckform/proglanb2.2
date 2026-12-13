#include "array_ops.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>

namespace ops {

void fillRandom(std::vector<int>& a, int n, int lo, int hi) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(lo, hi);
    a.assign(n, 0);
    for (int& x : a) x = dist(gen);
}

void print(const std::vector<int>& a, std::size_t perLine) {
    for (std::size_t i = 0; i < a.size(); ++i) {
        std::cout << std::setw(4) << a[i];
        if ((i + 1) % perLine == 0 || i + 1 == a.size()) std::cout << "\n";
    }
}

bool isSorted(const std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

MinMax findMinMax(const std::vector<int>& a) {
    if (a.empty()) throw std::invalid_argument("массив пуст");
    MinMax r{a[0], a[0]};
    for (std::size_t i = 1; i < a.size(); ++i) {
        if (a[i] < r.min) r.min = a[i];
        if (a[i] > r.max) r.max = a[i];
    }
    return r;
}

MinMax minMaxSorted(const std::vector<int>& sorted) {
    if (sorted.empty()) throw std::invalid_argument("массив пуст");
    return {sorted.front(), sorted.back()};
}

int roundedMidpoint(const MinMax& mm) {
    return static_cast<int>(std::lround((static_cast<double>(mm.min) + mm.max) / 2.0));
}

std::vector<std::size_t> findAll(const std::vector<int>& a, int value) {
    std::vector<std::size_t> idx;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] == value) idx.push_back(i);
    return idx;
}

std::size_t lowerBound(const std::vector<int>& s, int x) {
    std::size_t lo = 0, hi = s.size();
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        if (s[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

std::size_t upperBound(const std::vector<int>& s, int x) {
    std::size_t lo = 0, hi = s.size();
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        if (s[mid] <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int binarySearch(const std::vector<int>& sorted, int x) {
    const std::size_t i = lowerBound(sorted, x);
    return (i < sorted.size() && sorted[i] == x) ? static_cast<int>(i) : -1;
}

int linearSearch(const std::vector<int>& a, int x) {
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] == x) return static_cast<int>(i);
    return -1;
}

std::size_t countLess(const std::vector<int>& a, int x) {
    std::size_t cnt = 0;
    for (int v : a)
        if (v < x) ++cnt;
    return cnt;
}

std::size_t countGreater(const std::vector<int>& a, int x) {
    std::size_t cnt = 0;
    for (int v : a)
        if (v > x) ++cnt;
    return cnt;
}

void swapElements(std::vector<int>& a, std::size_t i, std::size_t j) { std::swap(a[i], a[j]); }

namespace {
void reverseRange(std::vector<int>& a, std::size_t from, std::size_t to) {
    while (from + 1 < to) std::swap(a[from++], a[--to]);
}
}

void rotateRight(std::vector<int>& a, long long k) {
    const long long n = static_cast<long long>(a.size());
    if (n == 0) return;
    const std::size_t shift = static_cast<std::size_t>(((k % n) + n) % n);
    reverseRange(a, 0, a.size());
    reverseRange(a, 0, shift);
    reverseRange(a, shift, a.size());
}

long long sumAtEvenIndices(const std::vector<int>& a) {
    long long s = 0;
    for (std::size_t i = 0; i < a.size(); i += 2) s += a[i];
    return s;
}

}
