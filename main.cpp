#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "array_ops.h"
#include "sorts.h"
#include "timing.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

constexpr int kN = 100;
constexpr int kReps = 1000;
constexpr int kSortReps = 500;

void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

template <class T>
bool readValue(const char* prompt, T& out) {
    std::cout << prompt;
    if (std::cin >> out) return true;
    if (std::cin.eof()) return false;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Ошибка ввода, нужно число.\n";
    return false;
}

std::vector<int> sortedCopy(const std::vector<int>& a) {
    std::vector<int> s = a;
    sorts::quickSort(s);
    return s;
}

std::string padRight(const std::string& s, std::size_t width) {
    std::size_t chars = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++chars;
    return s + std::string(chars < width ? width - chars : 0, ' ');
}

void printTime(const char* label, double us) {
    std::cout << "  " << padRight(label, 36) << std::setw(10) << us << " мкс\n";
}

void createRandom(std::vector<int>& arr) {
    ops::fillRandom(arr, kN);
    std::cout << "Создан массив из " << kN << " случайных чисел [-99, 99]:\n";
    ops::print(arr);
}

void createManual(std::vector<int>& arr) {
    int n = 0;
    if (!readValue("Размер массива (1..1000): ", n)) return;
    if (n < 1 || n > 1000) { std::cout << "Ошибка. Размер должен быть от 1 до 1000.\n"; return; }
    std::vector<int> tmp(n);
    for (int i = 0; i < n; ++i) {
        const std::string prompt = "a[" + std::to_string(i) + "] = ";
        if (!readValue(prompt.c_str(), tmp[i])) return;
    }
    arr = tmp;
    std::cout << "Массив создан.\n";
}

void doSorts(const std::vector<int>& arr) {
    struct Entry { const char* name; const char* complexity; void (*fn)(std::vector<int>&); };
    const Entry list[] = {
        {"Пузырьковая",  "O(n^2)",     sorts::bubbleSort},
        {"Вставками",    "O(n^2)",     sorts::insertionSort},
        {"Выбором",      "O(n^2)",     sorts::selectionSort},
        {"Шейкерная",    "O(n^2)",     sorts::cocktailSort},
        {"Быстрая",      "O(n log n)", sorts::quickSort},
    };
    std::cout << "Среднее время сортировки (за " << kSortReps << " запусков, копия массива в замер не входит):\n";
    std::vector<int> work;
    for (const Entry& e : list) {
        const double us = timing::averagePreparedUs([&] { work = arr; }, [&] { e.fn(work); }, kSortReps);
        std::cout << "  " << padRight(e.name, 14) << padRight(e.complexity, 12)
                  << std::setw(10) << us << " мкс   "
                  << (ops::isSorted(work) ? "результат верный" : "ОШИБКА: не отсортирован") << "\n";
    }
    std::cout << "Отсортированный массив:\n";
    ops::print(sortedCopy(arr));
}

void doMinMax(const std::vector<int>& arr) {
    const std::vector<int> sorted = sortedCopy(arr);
    ops::MinMax unsortedRes{}, sortedRes{};
    const double t1 = timing::averageUs([&] { unsortedRes = ops::findMinMax(arr);
                                              timing::sink(unsortedRes.min + unsortedRes.max); }, kReps);
    const double t2 = timing::averageUs([&] { sortedRes = ops::minMaxSorted(sorted);
                                              timing::sink(sortedRes.min + sortedRes.max); }, kReps);
    std::cout << "Неотсортированный массив: min = " << unsortedRes.min << ", max = " << unsortedRes.max << "\n";
    std::cout << "Отсортированный массив:   min = " << sortedRes.min << ", max = " << sortedRes.max << "\n";
    std::cout << "Среднее время (за " << kReps << " повторов):\n";
    printTime("полный проход, неотсортированный", t1);
    printTime("крайние элементы, отсортированный", t2);
}

void doMidpoint(const std::vector<int>& arr) {
    const ops::MinMax mm = ops::findMinMax(arr);
    const int mid = ops::roundedMidpoint(mm);
    std::vector<std::size_t> idx;
    const double t = timing::averageUs([&] {
        const int m = ops::roundedMidpoint(ops::findMinMax(arr));
        idx = ops::findAll(arr, m);
        timing::sink(static_cast<long long>(idx.size()));
    }, kReps);
    std::cout << "min = " << mm.min << ", max = " << mm.max
              << ", (min + max) / 2 = " << (mm.min + mm.max) / 2.0 << " -> округлённо " << mid << "\n";
    std::cout << "Количество элементов, равных " << mid << ": " << idx.size() << "\n";
    if (!idx.empty()) {
        std::cout << "Индексы:";
        for (std::size_t i : idx) std::cout << " " << i;
        std::cout << "\n";
    }
    printTime("время (min/max + поиск индексов)", t);
}

void doCountLess(const std::vector<int>& arr) {
    int a = 0;
    if (!readValue("Введите a: ", a)) return;
    const std::vector<int> sorted = sortedCopy(arr);
    std::size_t cnt = 0, linCnt = 0;
    const double tb = timing::averageUs([&] { cnt = ops::lowerBound(sorted, a);
                                              timing::sink(static_cast<long long>(cnt)); }, kReps);
    const double tl = timing::averageUs([&] { linCnt = ops::countLess(sorted, a);
                                              timing::sink(static_cast<long long>(linCnt)); }, kReps);
    std::cout << "Элементов меньше " << a << ": " << cnt << "\n";
    printTime("бинарный поиск границы", tb);
    printTime("линейный подсчёт", tl);
}

void doCountGreater(const std::vector<int>& arr) {
    int b = 0;
    if (!readValue("Введите b: ", b)) return;
    const std::vector<int> sorted = sortedCopy(arr);
    std::size_t cnt = 0, linCnt = 0;
    const double tb = timing::averageUs([&] { cnt = sorted.size() - ops::upperBound(sorted, b);
                                              timing::sink(static_cast<long long>(cnt)); }, kReps);
    const double tl = timing::averageUs([&] { linCnt = ops::countGreater(sorted, b);
                                              timing::sink(static_cast<long long>(linCnt)); }, kReps);
    std::cout << "Элементов больше " << b << ": " << cnt << "\n";
    printTime("бинарный поиск границы", tb);
    printTime("линейный подсчёт", tl);
}

void doSearch(const std::vector<int>& arr) {
    int x = 0;
    if (!readValue("Какое число искать: ", x)) return;
    const std::vector<int> sorted = sortedCopy(arr);
    int binIdx = -1, linIdx = -1;
    const double tb = timing::averageUs([&] { binIdx = ops::binarySearch(sorted, x); timing::sink(binIdx); }, kReps);
    const double tl = timing::averageUs([&] { linIdx = ops::linearSearch(sorted, x); timing::sink(linIdx); }, kReps);
    if (binIdx < 0) std::cout << "Число " << x << " в массиве не найдено.\n";
    else            std::cout << "Число " << x << " найдено в отсортированном массиве, индекс " << binIdx << ".\n";
    std::cout << "Среднее время (за " << kReps << " повторов):\n";
    printTime("бинарный поиск", tb);
    printTime("перебор", tl);
    if (tb > 0) std::cout << "  перебор медленнее в " << std::setprecision(2) << tl / tb << " раза"
                          << std::setprecision(3) << "\n";
}

void doSwap(std::vector<int>& arr) {
    int i = 0, j = 0;
    if (!readValue("Индекс 1 (с нуля): ", i) || !readValue("Индекс 2 (с нуля): ", j)) return;
    const int n = static_cast<int>(arr.size());
    if (i < 0 || i >= n || j < 0 || j >= n) {
        std::cout << "Ошибка. Индексы должны быть в диапазоне 0.." << n - 1 << ".\n";
        return;
    }
    std::vector<int> work = arr;
    const double t = timing::averageUs([&] { ops::swapElements(work, i, j); timing::sink(work[i]); }, kReps);
    std::cout << "До:    a[" << i << "] = " << arr[i] << ", a[" << j << "] = " << arr[j] << "\n";
    ops::swapElements(arr, i, j);
    std::cout << "После: a[" << i << "] = " << arr[i] << ", a[" << j << "] = " << arr[j] << "\n";
    printTime("время одного обмена", t);
}

void doRotate(std::vector<int>& arr) {
    long long k = 0;
    if (!readValue("K (сдвиг вправо): ", k)) return;
    std::cout << "До:\n";
    ops::print(arr);
    ops::rotateRight(arr, k);
    std::cout << "После сдвига вправо на " << k << ":\n";
    ops::print(arr);
    std::cout << "Сумма элементов на чётных позициях (индексы 0, 2, 4, ...): "
              << ops::sumAtEvenIndices(arr) << "\n";
}

}

int main() {
    setupConsole();
    std::cout << std::fixed << std::setprecision(3);

    std::vector<int> arr;
    ops::fillRandom(arr, kN);

    for (;;) {
        std::cout << "\n=== Меню (в массиве " << arr.size() << " элементов) ===\n"
                  << " 1 - новый случайный массив (N = " << kN << ")\n"
                  << " 2 - ввести массив вручную\n"
                  << " 3 - показать массив\n"
                  << " 4 - сортировки и время\n"
                  << " 5 - min/max (отсортированный и нет) и время\n"
                  << " 6 - среднее min/max, индексы совпадений\n"
                  << " 7 - количество элементов меньше a\n"
                  << " 8 - количество элементов больше b\n"
                  << " 9 - бинарный поиск и перебор\n"
                  << "10 - обмен элементов по индексам\n"
                  << "11 - ИДЗ: циклический сдвиг вправо на K\n"
                  << " 0 - выход\n";
        int cmd = -1;
        if (!readValue("Выбор: ", cmd)) { if (std::cin.eof()) break; continue; }

        try {
        switch (cmd) {
            case 0:  return 0;
            case 1:  createRandom(arr); break;
            case 2:  createManual(arr); break;
            case 3:  ops::print(arr); break;
            case 4:  doSorts(arr); break;
            case 5:  doMinMax(arr); break;
            case 6:  doMidpoint(arr); break;
            case 7:  doCountLess(arr); break;
            case 8:  doCountGreater(arr); break;
            case 9:  doSearch(arr); break;
            case 10: doSwap(arr); break;
            case 11: doRotate(arr); break;
            default: std::cout << "Неизвестный пункт меню.\n";
        }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}
