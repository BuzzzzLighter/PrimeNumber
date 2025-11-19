#include "PrimeNumber.h"
#include <iostream>
#include <vector>
#include <locale.h>
#include <chrono>
#include <iomanip>

int main() {
    setlocale(LC_ALL, "Russian");

    std::vector<size_t> sizes = {50, 1000, 5000, 20000, 50000, 100000, 1000000, 10000000 };
    std::vector<int> threadCounts = { 1, 2, 4, 8 };

    std::cout << std::left;
    std::cout << std::setw(15) << "Размер"
        << std::setw(10) << "Потоки"
        << std::setw(20) << "Seq time"
        << std::setw(20) << "Par time"
        << std::setw(15) << "Seq/Par"
        << std::setw(15) << "Простых"
        << "\n";

    std::cout << std::string(95, '-') << "\n";

    for (size_t n : sizes) {

        std::vector<int> arr(n, 999983);
        arr.back() = 10;

        NumberChecker checker(arr);

        auto start = std::chrono::high_resolution_clock::now();
        size_t seqCount = checker.runSequential();
        auto end = std::chrono::high_resolution_clock::now();
        double seqTime = std::chrono::duration<double>(end - start).count();

        for (int t : threadCounts) {

            start = std::chrono::high_resolution_clock::now();
            size_t parCount = checker.runParallel(t);
            end = std::chrono::high_resolution_clock::now();
            double parTime = std::chrono::duration<double>(end - start).count();

            std::cout << std::setw(15) << n
                << std::setw(10) << t
                << std::setw(20) << seqTime
                << std::setw(20) << parTime
                << std::setw(15) << (seqTime / parTime)
                << std::setw(15) << parCount
                << "\n";
        }

        std::cout << std::string(95, '-') << "\n";
    }

    return 0;
}
