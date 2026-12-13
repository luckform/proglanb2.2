#include "sorts.h"

#include <utility>

namespace sorts {

void bubbleSort(std::vector<int>& a) {
    const int n = static_cast<int>(a.size());
    for (int i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (int j = 0; j + 1 < n - i; ++j) {
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapped = true; }
        }
        if (!swapped) break;
    }
}

void insertionSort(std::vector<int>& a) {
    const int n = static_cast<int>(a.size());
    for (int i = 1; i < n; ++i) {
        const int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

void selectionSort(std::vector<int>& a) {
    const int n = static_cast<int>(a.size());
    for (int i = 0; i + 1 < n; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx]) minIdx = j;
        if (minIdx != i) std::swap(a[i], a[minIdx]);
    }
}

void cocktailSort(std::vector<int>& a) {
    int left = 0, right = static_cast<int>(a.size()) - 1;
    bool swapped = true;
    while (swapped && left < right) {
        swapped = false;
        for (int i = left; i < right; ++i)
            if (a[i] > a[i + 1]) { std::swap(a[i], a[i + 1]); swapped = true; }
        --right;
        for (int i = right; i > left; --i)
            if (a[i - 1] > a[i]) { std::swap(a[i - 1], a[i]); swapped = true; }
        ++left;
    }
}

namespace {
void quickSortRange(std::vector<int>& a, int lo, int hi) {
    while (lo < hi) {
        const int pivot = a[lo + (hi - lo) / 2];
        int i = lo, j = hi;
        while (i <= j) {
            while (a[i] < pivot) ++i;
            while (a[j] > pivot) --j;
            if (i <= j) { std::swap(a[i], a[j]); ++i; --j; }
        }
        if (j - lo < hi - i) { quickSortRange(a, lo, j); lo = i; }
        else                 { quickSortRange(a, i, hi); hi = j; }
    }
}
}

void quickSort(std::vector<int>& a) {
    if (a.size() > 1) quickSortRange(a, 0, static_cast<int>(a.size()) - 1);
}

}
