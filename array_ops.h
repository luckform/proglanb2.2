#pragma once
#include <cstddef>
#include <vector>

namespace ops {

struct MinMax { int min; int max; };

void fillRandom(std::vector<int>& a, int n, int lo = -99, int hi = 99);
void print(const std::vector<int>& a, std::size_t perLine = 10);
bool isSorted(const std::vector<int>& a);

MinMax findMinMax(const std::vector<int>& a);
MinMax minMaxSorted(const std::vector<int>& sorted);
int roundedMidpoint(const MinMax& mm);
std::vector<std::size_t> findAll(const std::vector<int>& a, int value);

std::size_t lowerBound(const std::vector<int>& sorted, int x);
std::size_t upperBound(const std::vector<int>& sorted, int x);
int binarySearch(const std::vector<int>& sorted, int x);
int linearSearch(const std::vector<int>& a, int x);

std::size_t countLess(const std::vector<int>& a, int x);
std::size_t countGreater(const std::vector<int>& a, int x);

void swapElements(std::vector<int>& a, std::size_t i, std::size_t j);

void rotateRight(std::vector<int>& a, long long k);
long long sumAtEvenIndices(const std::vector<int>& a);

}
