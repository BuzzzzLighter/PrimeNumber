#include <thread>
#include <iostream>
#include <vector> 
#include <chrono> 
#include <cmath>
#include "PrimeNumber.h"


NumberChecker::NumberChecker(const std::vector<int>& arr) : data(arr) {};

bool NumberChecker::isPrime(int n) const{
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

void NumberChecker::checkRange(size_t start, size_t end, size_t& localCount) {
    for (size_t i = start; i < end; i++) {
        if (isPrime(data[i])) {
            localCount++;
        }
    }
}

size_t NumberChecker::runSequential() const {
    size_t count = 0;
    for (int x : data) {
        if (isPrime(x)) count++;
    }
    return count;
}

size_t NumberChecker::runParallel(unsigned numThreads) {
    if (numThreads == 0) numThreads = 4;

    size_t chunk = data.size() / numThreads;
    std::vector<std::thread> threads;
    std::vector<size_t> localCounts(numThreads, 0);

    for (unsigned i = 0; i < numThreads; i++) {
        size_t begin = i * chunk;
        size_t end = (i == numThreads - 1) ? data.size() : begin + chunk;

        threads.emplace_back(&NumberChecker::checkRange, this, begin, end, std::ref(localCounts[i]));
    }

    for (auto& th : threads) {
        th.join();
    }

    size_t total = 0;
    for (size_t v : localCounts) total += v;
    return total;
}

//вернуть число простых чисел в массиве