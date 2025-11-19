#include <gtest/gtest.h>
#include "PrimeNumber.h"
#include <vector>

bool isPrimeForTest(int n) {
	if (n < 2) return false;
	for (int i = 2; i * i <= n; ++i)
		if (n % i == 0) return false;
	return true;
}

TEST(isPrimeTest, primeNumberTrue) {
	NumberChecker checker();
	EXPECT_EQ(isPrimeForTest(7), true);
}

TEST(isPrimeNumber, primeNumberFalse) {
	NumberChecker checker();
	EXPECT_EQ(isPrimeForTest(10), false);
}


TEST(runSequential, array) {
	std::vector<int> vec = { 2, 3, 4, 5, 6, 7, 8, 9 };
	NumberChecker checker(vec);
	EXPECT_EQ(checker.runSequential(), 4);
}

TEST(runSequential, emptyArray) {
	std::vector<int> vec = {};
	NumberChecker checker(vec);
	EXPECT_EQ(checker.runSequential(), 0);
}

TEST(RunParallelTest, EqualsSequential_OneThread) {
	std::vector<int> vec = { 2, 3, 4, 5, 11 };
	NumberChecker nc(vec);
	EXPECT_EQ(nc.runParallel(1), nc.runSequential());
}