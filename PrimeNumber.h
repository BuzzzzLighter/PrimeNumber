#pragma once
#include <vector>
#include <thread>
#include <mutex>

class NumberChecker {
private:
    const std::vector<int>& data;
    bool isPrime(int n) const;
    void checkRange(size_t start, size_t end, size_t& localCount);

public:
    explicit NumberChecker(const std::vector<int>& arr);

    size_t runSequential() const;
    size_t runParallel(unsigned numThreads);
};


